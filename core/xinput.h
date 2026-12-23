#ifndef BATTERYSENTINEL_XINPUT_H
#define BATTERYSENTINEL_XINPUT_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BATTERYSENTINEL_MAX_XINPUT_SLOTS 4

typedef struct batterysentinel_pad_report {
    int percent, status, wireless;
} batterysentinel_pad_report_t;

int batterysentinel_pad_level(int status, int full, int remaining, int has_rate);
int batterysentinel_pad_report(uint16_t vid, uint16_t pid, batterysentinel_pad_report_t *out);

typedef struct batterysentinel_xinput_battery {
    uint8_t slot;
    uint8_t battery_type;
    int8_t battery_percent; /**< 0..100, or -1 if unsupported/disconnected */
    int is_wired;
} batterysentinel_xinput_battery_t;

/** Pure battery type/level mapper (unit-testable without hardware). */
int batterysentinel_xinput_map_battery(uint8_t type, uint8_t level, int *out_pct, int *out_wired);

/**
 * Dynamically load xinput1_4.dll / xinput9_1_0.dll and query slots 0..3.
 * Returns count of active wireless/wired controllers with battery info.
 */
size_t batterysentinel_xinput_enumerate(batterysentinel_xinput_battery_t *out, size_t max_count);
size_t batterysentinel_xinput_enumerate_except(batterysentinel_xinput_battery_t *out, size_t max_count, unsigned skip_slots);

/* Diagnostic sessions only. 0:0 means system overview. Returns UTF-8 bytes
 * written without NUL. Short output buffers end with a truncation marker. */
size_t batterysentinel_pad_diagnose(uint16_t vid, uint16_t pid, char *buf, size_t cap);

#ifdef __cplusplus
}
#endif

#endif /* BATTERYSENTINEL_XINPUT_H */
