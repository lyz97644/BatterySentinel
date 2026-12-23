#ifndef BATTERYSENTINEL_DEVICE_HISTORY_H
#define BATTERYSENTINEL_DEVICE_HISTORY_H

#include "../core/hid_enum.h"
#include "prototable.h"

/* Local hints, never commands, battery levels or indices into an older build. */
typedef struct {
    uint64_t device;
    uint64_t route;
    uint64_t view;
} batterysentinel_route_t;

typedef struct {
    batterysentinel_route_t entries[64];
    uint64_t pending[64]; /* Not persisted. A replacement needs two clean rounds. */
    uint64_t active;
    int dirty;
} batterysentinel_device_history_t;

void batterysentinel_history_load(batterysentinel_device_history_t *history, const wchar_t *ini);
int batterysentinel_history_save(const batterysentinel_device_history_t *history, const wchar_t *ini);
int batterysentinel_reading_is_live(const batterysentinel_proto_reading_t *r);

/* A nonzero result is a one-based index into the CURRENT table, valid only
 * for this enumeration. It can change ordering within a pass, never eligibility. */
uint16_t batterysentinel_history_preferred(const batterysentinel_device_history_t *history,
                                  const batterysentinel_hid_info_t *all, size_t count, size_t i,
                                  const proto_entry_t *table, size_t rows);
uint64_t batterysentinel_history_view(const char *id);
uint64_t batterysentinel_group_signature(const batterysentinel_hid_info_t *all, size_t count, size_t i);
void batterysentinel_history_begin(batterysentinel_device_history_t *history,
                          const batterysentinel_hid_info_t *all, size_t count);
uint64_t batterysentinel_history_lookup(const batterysentinel_device_history_t *history,
                               const batterysentinel_hid_info_t *all, size_t count, size_t i);
int batterysentinel_history_learn(batterysentinel_device_history_t *history,
                         const batterysentinel_hid_info_t *all, size_t count, size_t i,
                         const proto_entry_t *entry, uint64_t view);

#endif
