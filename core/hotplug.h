#ifndef BATTERYSENTINEL_HOTPLUG_H
#define BATTERYSENTINEL_HOTPLUG_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct batterysentinel_hotplug_snapshot {
    uint64_t hash;
    uint32_t iface_count;
    int initialized;
} batterysentinel_hotplug_snapshot_t;

uint64_t batterysentinel_hotplug_path_key(const wchar_t *path);

/**
 * Compute zero-open HID device interface list signature via cfgmgr32.
 * Returns 1 if the present HID path set changed (or snapshot wasn't initialized), 0 otherwise.
 */
int batterysentinel_hotplug_changed(batterysentinel_hotplug_snapshot_t *prev);

#ifdef __cplusplus
}
#endif

#endif /* BATTERYSENTINEL_HOTPLUG_H */
