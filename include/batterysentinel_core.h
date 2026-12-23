#ifndef BATTERYSENTINEL_CORE_H
#define BATTERYSENTINEL_CORE_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "batterysentinel_ui_api.h"
#include "batterysentinel_textbuf.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Maximum number of simultaneous merged devices managed by the backend. */
#define BATTERYSENTINEL_MAX_DEVICES BATTERYSENTINEL_SNAPSHOT_CAP

#define BATTERYSENTINEL_MIN_POLL_INTERVAL_MS 15000u
#define BATTERYSENTINEL_MAX_POLL_INTERVAL_MS 300000u

/** Standard backend error codes (0 = success, negative = failure). */
enum {
    BATTERYSENTINEL_OK = 0,
    BATTERYSENTINEL_ERR_INVALID_ARG = -1,
    BATTERYSENTINEL_ERR_NOMEM = -2,
    BATTERYSENTINEL_ERR_IO = -3,
    BATTERYSENTINEL_ERR_TIMEOUT = -4,
    BATTERYSENTINEL_ERR_NOT_FOUND = -5,
    BATTERYSENTINEL_ERR_BUFFER_TOO_SMALL = -6
};

typedef struct batterysentinel_engine batterysentinel_engine_t;

/** Probe CLI / diagnostic options. */
typedef struct batterysentinel_probe_opts {
    int dump_caps;         /**< Dump HidP value capabilities per interface. */
    int raw_feature_dump;  /**< Safely read Feature reports + brief passive read-only listen. */
    int include_bluetooth; /**< Include SetupDi Bluetooth battery scan. */
    int redact_instance_ids; /**< Omit Bluetooth instance IDs from shareable output. */
} batterysentinel_probe_opts_t;

typedef struct batterysentinel_diag_opts batterysentinel_diag_opts_t;
int batterysentinel_engine_collect_diagnostics(batterysentinel_engine_t *eng,
                                      const batterysentinel_diag_opts_t *opts,
                                      char *buf, size_t cap);

/** Optional callback signature matching batterysentinel_ui_on_devices_changed(). */
typedef void (*batterysentinel_ui_notify_fn)(const batterysentinel_device_view_t *devices, size_t count);

/** Engine creation configuration. Pass NULL for defaults. */
typedef struct batterysentinel_config {
    uint32_t poll_interval_ms;    /**< Default poll interval (0 = 15000 ms). */
    uint32_t passive_listen_ms;   /**< Passive listen budget per silent device (0 = 250 ms). */
    int debug_log;                /**< Non-zero to log diagnostics to stderr. */
    batterysentinel_ui_notify_fn ui_notify; /**< Optional UI push hook (NULL for headless CLI). */
} batterysentinel_config_t;

/** Create and initialize an BatterySentinel backend engine instance. */
batterysentinel_engine_t *batterysentinel_engine_create(const batterysentinel_config_t *cfg);

/** Keep the background HID poll interval within the supported low-frequency range. */
uint32_t batterysentinel_normalize_poll_interval_ms(uint32_t poll_interval_ms);

/** Update the background HID poll interval on the engine's polling thread. */
int batterysentinel_engine_set_poll_interval_ms(batterysentinel_engine_t *eng, uint32_t poll_interval_ms);

/* Worker thread only. A settings edit re-arms deadlines without querying devices. */
int batterysentinel_engine_reload_intervals(batterysentinel_engine_t *eng, uint64_t now_ms);
uint64_t batterysentinel_engine_next_poll(const batterysentinel_engine_t *eng, uint64_t fallback_ms);

/** Destroy engine instance and release internal resources. */
void batterysentinel_engine_destroy(batterysentinel_engine_t *eng);

/**
 * Run one discovery + telemetry poll cycle.
 * Uses cfgmgr32 zero-open path diffing unless force_rescan != 0.
 * Returns BATTERYSENTINEL_OK or negative error code.
 */
int batterysentinel_engine_poll(batterysentinel_engine_t *eng, int force_rescan);

/** Run an automatic poll, even when re-enumerating after startup or hotplug. */
int batterysentinel_engine_poll_background(batterysentinel_engine_t *eng, int force_rescan);

/* Worker-only discovery. A startup recheck with unchanged paths does no HID I/O. */
int batterysentinel_engine_discover(batterysentinel_engine_t *eng, int startup_recheck);
void batterysentinel_engine_invalidate_scan(batterysentinel_engine_t *eng);
/* UI thread. Remember the interface even if removal and arrival coalesce. */
void batterysentinel_engine_note_arrival(batterysentinel_engine_t *eng, const wchar_t *path);

/* Service the tray's Barracuda transactions between regular scans, on the polling thread. */
uint32_t batterysentinel_engine_barracuda_wait(const batterysentinel_engine_t *eng, uint32_t normal_wait_ms);
void batterysentinel_engine_service_barracuda(batterysentinel_engine_t *eng);
void batterysentinel_engine_stop_barracuda(batterysentinel_engine_t *eng);
/* Worker only. Retain the last visible snapshot while suspended. */
void batterysentinel_engine_drop_listeners(batterysentinel_engine_t *eng);

/** Reload external user rules (`devices.ini`) and reset broad-scan negative cache. */
void batterysentinel_engine_reload_rules(batterysentinel_engine_t *eng);

/** Copy current merged device snapshot into caller buffer; returns total device count. */
size_t batterysentinel_engine_get_devices(const batterysentinel_engine_t *eng,
                                 batterysentinel_device_view_t *out,
                                 size_t max_count);

/** Serialize current device snapshot into UTF-8 JSON. Returns bytes written or negative error. */
int batterysentinel_engine_format_json(const batterysentinel_engine_t *eng, char *buf, size_t buf_cap);

/** Populate batterysentinel_backend_ops_t callbacks bound to this engine instance. */
void batterysentinel_engine_bind_ui(batterysentinel_engine_t *eng, batterysentinel_backend_ops_t *out_ops);

/** Check whether UI/user requested quit via batterysentinel_backend_ops_t.request_quit. */
int batterysentinel_engine_quit_requested(const batterysentinel_engine_t *eng);

/** Run full probe dump (raw_feature_dump != 0 enables read-only Feature/passive inspection). */
int batterysentinel_probe_dump(int raw_feature_dump, FILE *out);

/** Run probe with explicit options struct. */
int batterysentinel_probe_run(const batterysentinel_probe_opts_t *opts, FILE *out);

/** Same probe output written through an in-memory or FILE text buffer. */
int batterysentinel_probe_run_tb(const batterysentinel_probe_opts_t *opts, batterysentinel_textbuf_t *tb);

#ifdef __cplusplus
}
#endif

#endif /* BATTERYSENTINEL_CORE_H */
