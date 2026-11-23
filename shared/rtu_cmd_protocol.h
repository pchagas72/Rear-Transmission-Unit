#ifndef RTU_CMD_PROTOCOL_H
#define RTU_CMD_PROTOCOL_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/*
 * Comandos estação → RTU (LoRa E32 transparent / futuro MQTT binário).
 * Distinto da telemetria (marker AA BB CC DD + 52 B).
 *
 * Frame:
 *   [0]     SYNC0 = 0xA5
 *   [1]     SYNC1 = 0x5A
 *   [2]     opcode (rtu_cmd_op_t)
 *   [3]     plen  (0..RTU_CMD_PAYLOAD_MAX)
 *   [4..]   payload (plen bytes, little-endian se multi-byte)
 *   [4+plen] crc8  (CRC-8/ATM poly 0x07 sobre opcode||plen||payload)
 *
 * Tamanho: 5 .. 13 bytes. light_blink: 9 bytes (plen=4).
 */

#define RTU_CMD_SYNC0           0xA5u
#define RTU_CMD_SYNC1           0x5Au
#define RTU_CMD_PAYLOAD_MAX     8u
#define RTU_CMD_FRAME_MAX       (4u + RTU_CMD_PAYLOAD_MAX + 1u) /* sync..crc */
#define RTU_CMD_FRAME_MIN       5u

typedef enum {
    RTU_CMD_KILL        = 0x01,
    RTU_CMD_START       = 0x02,
    RTU_CMD_LIGHT_ON    = 0x03,
    RTU_CMD_LIGHT_OFF   = 0x04,
    RTU_CMD_LED_ON      = 0x05,
    RTU_CMD_LED_OFF     = 0x06,
    RTU_CMD_BOX         = 0x07,
    RTU_CMD_BOX_OFF     = 0x08,
    RTU_CMD_COMING_ACK  = 0x09,
    RTU_CMD_LIGHT_BLINK = 0x0A, /* payload: n u16 LE, period_ms u16 LE */
} rtu_cmd_op_t;

/* CRC-8/ATM (mesmo poly da telemetria). */
static inline uint8_t rtu_cmd_crc8(const uint8_t *data, size_t len)
{
    uint8_t crc = 0;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++) {
            crc = (crc & 0x80u) ? (uint8_t)((crc << 1) ^ 0x07u) : (uint8_t)(crc << 1);
        }
    }
    return crc;
}

static inline uint8_t rtu_cmd_expected_plen(uint8_t opcode)
{
    return (opcode == (uint8_t)RTU_CMD_LIGHT_BLINK) ? 4u : 0u;
}

/*
 * Monta frame em out[]. Retorna tamanho total ou 0 se inválido.
 * payload pode ser NULL se plen == 0.
 */
static inline size_t rtu_cmd_pack(uint8_t *out, size_t out_cap,
                                  uint8_t opcode,
                                  const uint8_t *payload, uint8_t plen)
{
    if (out == NULL || plen > RTU_CMD_PAYLOAD_MAX) {
        return 0;
    }
    if (plen != rtu_cmd_expected_plen(opcode)) {
        return 0;
    }
    size_t total = 4u + (size_t)plen + 1u;
    if (out_cap < total) {
        return 0;
    }
    out[0] = RTU_CMD_SYNC0;
    out[1] = RTU_CMD_SYNC1;
    out[2] = opcode;
    out[3] = plen;
    if (plen > 0 && payload != NULL) {
        for (uint8_t i = 0; i < plen; i++) {
            out[4u + i] = payload[i];
        }
    }
    out[4u + plen] = rtu_cmd_crc8(&out[2], 2u + (size_t)plen);
    return total;
}

static inline size_t rtu_cmd_pack_u8(uint8_t *out, size_t out_cap, uint8_t opcode)
{
    return rtu_cmd_pack(out, out_cap, opcode, NULL, 0);
}

static inline size_t rtu_cmd_pack_light_blink(uint8_t *out, size_t out_cap,
                                             uint16_t n, uint16_t period_ms)
{
    uint8_t pl[4] = {
        (uint8_t)(n & 0xffu),
        (uint8_t)(n >> 8),
        (uint8_t)(period_ms & 0xffu),
        (uint8_t)(period_ms >> 8),
    };
    return rtu_cmd_pack(out, out_cap, (uint8_t)RTU_CMD_LIGHT_BLINK, pl, 4);
}

/*
 * Valida body já após sync: buf = opcode|plen|payload|crc (len = 2+plen+1).
 * Em sucesso preenche opcode/payload/plen.
 */
static inline bool rtu_cmd_check_body(const uint8_t *body, size_t body_len,
                                      uint8_t *opcode_out,
                                      const uint8_t **payload_out,
                                      uint8_t *plen_out)
{
    if (body == NULL || body_len < 3u) {
        return false;
    }
    uint8_t opcode = body[0];
    uint8_t plen = body[1];
    if (plen > RTU_CMD_PAYLOAD_MAX) {
        return false;
    }
    if (body_len != 2u + (size_t)plen + 1u) {
        return false;
    }
    if (plen != rtu_cmd_expected_plen(opcode)) {
        return false;
    }
    uint8_t crc = body[2u + plen];
    if (rtu_cmd_crc8(body, 2u + (size_t)plen) != crc) {
        return false;
    }
    if (opcode_out) {
        *opcode_out = opcode;
    }
    if (plen_out) {
        *plen_out = plen;
    }
    if (payload_out) {
        *payload_out = (plen > 0) ? &body[2] : NULL;
    }
    return true;
}

#endif
