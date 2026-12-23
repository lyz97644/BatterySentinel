#ifndef BATTERYSENTINEL_HID_PARSE_H
#define BATTERYSENTINEL_HID_PARSE_H

#include <stdint.h>
#include <stdio.h>

#include "hid_dev.h"
#include "../include/batterysentinel_textbuf.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Query standard HID battery / RF signal usages via HidP_GetValueCaps + HidD_GetFeature.
 * Sets *out_percent (0..100 or -1), *out_signal (0..100 or -1).
 * Returns 0 if a valid non-stub battery reading was obtained, -1 otherwise.
 */
int batterysentinel_hid_read_std_battery(batterysentinel_hid_dev_t *dev,
                                int *out_percent,
                                int *out_signal,
                                uint16_t *out_usage_page,
                                uint16_t *out_usage);

/** Dump Input/Output/Feature HidP_VALUE_CAPS to stream for `batterysentinel probe --dump`. */
void batterysentinel_hid_dump_caps(batterysentinel_hid_dev_t *dev, FILE *out);

/** Same dump written through an in-memory/file text buffer (shared with diagnostics). */
void batterysentinel_hid_dump_caps_tb(batterysentinel_hid_dev_t *dev, batterysentinel_textbuf_t *tb);

/** Collect unique Feature Report IDs (always starting with 0x00) for safe read-only probing. */
size_t batterysentinel_hid_collect_feature_rids(batterysentinel_hid_dev_t *dev, uint8_t *out_rids, size_t max_rids);

/** Collect unique Output Report IDs declared in HidP_Output ValueCaps (falls back to 0x00 if none). */
size_t batterysentinel_hid_collect_output_rids(batterysentinel_hid_dev_t *dev, uint8_t *out_rids, size_t max_rids);

#ifdef __cplusplus
}
#endif

#endif /* BATTERYSENTINEL_HID_PARSE_H */
