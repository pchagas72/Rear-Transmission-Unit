#ifndef TELEMETRY_PACKETS_H
#define TELEMETRY_PACKETS_H

#include <stdint.h>
#include <stddef.h>

/*
 * Canonical LoRa / USB payload. Include this header from RTU, estação
 * cabeada and estação rádio (via packets.h wrapper). Python must keep
 * PACKET_FORMAT in telemetria/interface_e_servidor/src/server/services/parser.py
 * in lockstep — do not grow the packet.
 *
 * 52 bytes. Marker AA BB CC DD + payload = 56 bytes
 * (fits in a single E32 transparent-mode frame of 58 bytes).
 *
 * Temperatures: °C × 100 (same encoding as the STM32 CAN frames).
 * Accel: milli-g. Gyro: deg/s × 100.
 * BER/PER: 0–100, filled by the radio station (vehicle sends 0).
 * CRC-8/ATM (poly 0x07) over the first 51 bytes.
 */

#define FLAG_ACK_KILL       (1u << 0)
#define FLAG_ACK_START      (1u << 1)
#define FLAG_ACK_LIGHT_ON   (1u << 2)
#define FLAG_ACK_LIGHT_OFF  (1u << 3)
#define FLAG_FCU_IMU_OK     (1u << 4)
#define FLAG_FCU_CAN_OK     (1u << 5)
#define FLAG_FCU_RPM_WARN   (1u << 6)
#define FLAG_FCU_LINK_DOWN  (1u << 7)
#define FLAG_RCU_CAN_OK     (1u << 8)
#define FLAG_RCU_MLX_OK     (1u << 9)
#define FLAG_RCU_LINK_DOWN  (1u << 10)
#define FLAG_LINK_DOWN      (1u << 11)
#define FLAG_GPS_OK         (1u << 12)
#define FLAG_ACK_LED_ON     (1u << 13)
#define FLAG_ACK_LED_OFF    (1u << 14)
#define FLAG_LED_DEBUG      (1u << 15)

/* flags is full. ACS712 SoC unused — ACK frames reuse soc:
 * 0xBB box, 0xBC src_wire, 0xBD src_radio, 0xBE piloto→box (sticky until coming_ack). */
#define TELEM_SOC_ACK_BOX        0xBBu
#define TELEM_SOC_ACK_SRC_WIRE   0xBCu
#define TELEM_SOC_ACK_SRC_RADIO  0xBDu
#define TELEM_SOC_PILOT_BOX      0xBEu

#define ECU_STATE_BOOT        0
#define ECU_STATE_SELF_CHECK  1
#define ECU_STATE_RUNNING     2
#define ECU_STATE_ERROR       3
#define ECU_STATE_DOWN        4

typedef struct __attribute__((packed)) {
    uint16_t seq;
    float    voltage;
    uint8_t  soc;
    uint16_t rpm;
    uint16_t speed;
    float    gps_speed;
    int16_t  cvt_temp;
    int16_t  eng_temp;
    int16_t  roll;
    int16_t  pitch;
    int16_t  acc_x;
    int16_t  acc_y;
    int16_t  acc_z;
    int16_t  dps_x;
    int16_t  dps_y;
    int16_t  dps_z;
    uint16_t flags;
    float    latitude;
    float    longitude;
    uint8_t  fcu_state;
    uint8_t  rcu_state;
    uint8_t  fcu_boot_tries;
    uint8_t  rcu_boot_tries;
    uint8_t  per;
    uint8_t  ber;
    uint8_t  crc8;
} telemetry_packet_t;

typedef struct __attribute__((packed)) {
    uint32_t timestamp_ms;
    telemetry_packet_t telem;
} SD_Storage_Packet;

_Static_assert(sizeof(telemetry_packet_t) == 52, "telemetry_packet_t must stay 52 bytes");

static inline uint8_t telemetry_crc8(const telemetry_packet_t *pkt) {
    const uint8_t *data = (const uint8_t *)pkt;
    size_t len = offsetof(telemetry_packet_t, crc8);
    uint8_t crc = 0;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++) {
            crc = (crc & 0x80u) ? (uint8_t)((crc << 1) ^ 0x07u) : (uint8_t)(crc << 1);
        }
    }
    return crc;
}

static inline uint8_t ecu_state_to_wire(int state) {
    return (state < 0) ? (uint8_t)ECU_STATE_ERROR : (uint8_t)state;
}

#endif
