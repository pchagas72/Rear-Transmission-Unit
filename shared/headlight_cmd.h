#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

/*
 * CAN 0x700 (HEADLIGHTS):
 *   DLC 1: data[0] = 0 off / 1 on  (cancels a running blink on the wheel)
 *   DLC 5: data[0] = 2 blink, data[1..2] count LE, data[3..4] period_ms LE
 * The wheel ESP runs the on/off loop. Station and RTU send one frame.
 */

#define HEADLIGHT_OP_OFF    0u
#define HEADLIGHT_OP_ON     1u
#define HEADLIGHT_OP_BLINK  2u
#define HEADLIGHT_BLINK_DLC 5

#define LIGHT_BLINK_N_MAX   65535u
#define LIGHT_BLINK_MS_MIN  10u
#define LIGHT_BLINK_MS_MAX  60000u

static inline void headlight_pack_blink(uint8_t out[5], uint16_t n, uint16_t ms)
{
    out[0] = (uint8_t)HEADLIGHT_OP_BLINK;
    out[1] = (uint8_t)(n & 0xffu);
    out[2] = (uint8_t)(n >> 8);
    out[3] = (uint8_t)(ms & 0xffu);
    out[4] = (uint8_t)(ms >> 8);
}

static inline bool parse_light_blink_line(const char *line, unsigned *n, unsigned *ms)
{
    unsigned count = 0;
    unsigned period = 0;
    if (line == NULL || n == NULL || ms == NULL) {
        return false;
    }
    if (sscanf(line, "light_blink %u %u", &count, &period) != 2) {
        return false;
    }
    if (count < 1u || count > LIGHT_BLINK_N_MAX) {
        return false;
    }
    if (period < LIGHT_BLINK_MS_MIN || period > LIGHT_BLINK_MS_MAX) {
        return false;
    }
    *n = count;
    *ms = period;
    return true;
}
