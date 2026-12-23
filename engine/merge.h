#ifndef BATTERYSENTINEL_MERGE_H
#define BATTERYSENTINEL_MERGE_H

#include <stddef.h>
#include <stdint.h>

#include "frame.h"
#include "batterysentinel_core.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BATTERYSENTINEL_ASLEEP_KEEP_MS 300000ULL

typedef struct batterysentinel_device_slot {
    int in_use;
    int drop_when_missing;
    int has_vendor_identity;
    int missed_basilisk;
    int poll_deferred;
    uint64_t poll_due_ms;
    /* A single card may represent both the receiver and charging cable. */
    char poll_group[2][64];
    uint16_t poll_channel[2];
    batterysentinel_device_view_t view;
    uint64_t last_seen_ms;
    uint64_t last_valid_ms;
    char last_stable_id[64];
    wchar_t raw_name[64];
    wchar_t alias[64];
} batterysentinel_device_slot_t;

typedef struct batterysentinel_saved_alias {
    char id[64];
    wchar_t alias[64];
} batterysentinel_saved_alias_t;

typedef struct batterysentinel_merge_state {
    batterysentinel_device_slot_t slots[BATTERYSENTINEL_MAX_DEVICES];
    char pinned_id[64];
    batterysentinel_saved_alias_t saved_aliases[BATTERYSENTINEL_MAX_DEVICES];
    size_t saved_alias_count;
} batterysentinel_merge_state_t;

/** A nonzero channel identifies a shared receiver slot or OMNI collection. */
int batterysentinel_merge_deferred(const batterysentinel_merge_state_t *m, const char *group, unsigned channel);

/** Initialize merge state. */
void batterysentinel_merge_init(batterysentinel_merge_state_t *m);

/** Set/clear pinned device ID (shown first). */
void batterysentinel_merge_set_pin(batterysentinel_merge_state_t *m, const char *device_id);

/** Set user display alias for a device ID. */
int batterysentinel_merge_set_alias(batterysentinel_merge_state_t *m, const char *device_id, const wchar_t *alias);

/** Apply a batch of raw protocol readings at `now_ms`, deduplicating and retaining sleeping devices. */
void batterysentinel_merge_apply(batterysentinel_merge_state_t *m,
                        const batterysentinel_proto_reading_t *readings,
                        size_t count,
                        uint64_t now_ms);

/** Preview live readings on a disposable copy without aging unrelated devices. */
void batterysentinel_merge_apply_preview(batterysentinel_merge_state_t *copy, const batterysentinel_proto_reading_t *live,
                                size_t count, uint64_t now_ms);

/** Apply a Barracuda reading between complete scans, without aging other slots. */
void batterysentinel_merge_apply_barracuda(batterysentinel_merge_state_t *m, const batterysentinel_proto_reading_t *reading,
                                  uint64_t now_ms);

/** Copy sorted merged snapshots into caller buffer; returns total active count. */
size_t batterysentinel_merge_export(const batterysentinel_merge_state_t *m,
                           batterysentinel_device_view_t *out,
                           size_t max_count);

#ifdef __cplusplus
}
#endif

#endif /* BATTERYSENTINEL_MERGE_H */
