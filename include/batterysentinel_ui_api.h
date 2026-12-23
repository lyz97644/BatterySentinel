#ifndef BATTERYSENTINEL_UI_API_H
#define BATTERYSENTINEL_UI_API_H

#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @file batterysentinel_ui_api.h
 * @brief Stable C ABI contract between BatterySentinel C11 backend (core/engine) and Route A UI.
 *
 * Threading & Ownership Rules:
 * - All strings inside batterysentinel_device_view_t are NUL-terminated fixed buffers owned by value.
 * - Backend -> UI calls (batterysentinel_ui_*) run on or safely marshal to the UI Win32 thread.
 * - UI -> Backend callbacks (batterysentinel_backend_ops_t) must return quickly without blocking
 *   the UI render/message thread on HID I/O; backend dispatches async work internally.
 */
#define BATTERYSENTINEL_UI_API_VERSION 3

/** Peripheral category used by UI to render device vector glyphs. */
typedef enum batterysentinel_device_kind {
    BATTERYSENTINEL_DEV_UNKNOWN = 0,
    BATTERYSENTINEL_DEV_MOUSE,
    BATTERYSENTINEL_DEV_KEYBOARD,
    BATTERYSENTINEL_DEV_HEADSET,
    BATTERYSENTINEL_DEV_EARBUDS,
    BATTERYSENTINEL_DEV_GAMEPAD,
    BATTERYSENTINEL_DEV_STYLUS,
    BATTERYSENTINEL_DEV_SPEAKER,
    BATTERYSENTINEL_DEV_OTHER
} batterysentinel_device_kind_t;

/** Active transport link for the merged device view. */
typedef enum batterysentinel_conn_kind {
    BATTERYSENTINEL_CONN_UNKNOWN = 0,
    BATTERYSENTINEL_CONN_DONGLE_24G,
    BATTERYSENTINEL_CONN_BLUETOOTH,
    BATTERYSENTINEL_CONN_WIRED,
    BATTERYSENTINEL_CONN_NEARLINK
} batterysentinel_conn_kind_t;

/** Power & connectivity state of the peripheral. */
typedef enum batterysentinel_power_state {
    BATTERYSENTINEL_PWR_UNKNOWN = 0,
    BATTERYSENTINEL_PWR_DISCHARGING,
    BATTERYSENTINEL_PWR_CHARGING,
    BATTERYSENTINEL_PWR_FULL,
    BATTERYSENTINEL_PWR_SLEEPING,
    BATTERYSENTINEL_PWR_OFFLINE
} batterysentinel_power_state_t;

#define BATTERYSENTINEL_SNAPSHOT_CAP 32

/** A preview is temporary and never completes a scan. */
enum {
    BATTERYSENTINEL_PREVIEW_STARTUP = 1,
    BATTERYSENTINEL_PREVIEW_CLEAR_STARTUP,
    BATTERYSENTINEL_PREVIEW_ARRIVAL,
    BATTERYSENTINEL_PREVIEW_CLEAR_ARRIVAL
};

/** Immutable snapshot of one merged peripheral for UI display. */
typedef struct batterysentinel_device_view {
    char id[64];                       /**< Stable cross-channel ID (e.g. unitid/serial/vidpid). */
    wchar_t name[64];                  /**< Display name or user alias. */
    wchar_t brand[32];                 /**< Manufacturer / brand display label. */
    uint16_t vid;                      /**< USB/BT Vendor ID (0 if unavailable). */
    uint16_t pid;                      /**< USB/BT Product ID (0 if unavailable). */
    batterysentinel_device_kind_t kind;         /**< Peripheral form factor for glyph selection. */
    batterysentinel_conn_kind_t conn;           /**< Current active transport channel. */
    batterysentinel_power_state_t power_state;  /**< Charging / discharging / sleep / offline state. */
    int8_t battery_percent;            /**< 0..100, or -1 if unknown/unavailable. */
    uint16_t voltage_mv;               /**< Millivolts, or 0 if unavailable. */
    int8_t signal_percent;             /**< 0..100 RF signal quality, or -1 if unavailable. */
    uint8_t is_low_battery;            /**< 1 if battery_percent >= 0 && <= 10, else 0. */
    uint8_t is_estimated;              /**< 1 if estimated from voltage curve or coarse step. */
    uint64_t updated_ms;               /**< GetTickCount64() timestamp of last valid sample. */
    int8_t battery_left;               /**< Left earbud percent, -1 when not reported. */
    int8_t battery_right;              /**< Right earbud percent, -1 when not reported. */
    int8_t battery_case;               /**< Charging case percent, -1 when not reported. */
    uint8_t battery_parts;             /**< 1 when the component levels above are populated. */
    uint8_t startup_preview;           /**< 0 = committed, otherwise BATTERYSENTINEL_PREVIEW_*. */
    uint8_t reserved_pad[2];
} batterysentinel_device_view_t;

#define BATTERYSENTINEL_DIAG_AGENT_PROBE 2
#define BATTERYSENTINEL_AGENT_PROBE_HEADER "BatterySentinel probe --redact v1"
/* Upper bound for 128 interfaces x 3 report types x 64 value + button caps. */
#define BATTERYSENTINEL_AGENT_REPORT_CAP (6u * 1024u * 1024u)

/** One read-only diagnostic request queued by a UI window. */
typedef struct batterysentinel_diag_request {
    uint32_t struct_size;
    wchar_t brand_hint[48];
    wchar_t model_hint[64];
    uint8_t conn_hint;   /**< 0 unknown, 1 2.4G, 2 Bluetooth, 3 Wired. */
    uint8_t kind;        /**< 0 device adaptation, 1 bug report, 2 full redacted local probe. */
    uint8_t reserved[2];
} batterysentinel_diag_request_t;

/** Callbacks provided by the backend for UI-initiated actions. */
typedef struct batterysentinel_backend_ops {
    void (*request_refresh)(void *ctx);
    int (*set_pinned_device)(void *ctx, const char *device_id);
    int (*set_device_alias)(void *ctx, const char *device_id, const wchar_t *alias);
    int (*set_autostart)(void *ctx, int enabled);
    int (*get_autostart)(void *ctx);
    void (*request_quit)(void *ctx);
    /** Non-blocking: returns 0 when queued, -1 when another diagnostic is running. */
    int (*request_diagnostics)(void *ctx, const batterysentinel_diag_request_t *req);
} batterysentinel_backend_ops_t;

/** Initialize UI subsystem and tray integration. Returns 0 on success, non-zero on error. */
int batterysentinel_ui_init(const batterysentinel_backend_ops_t *ops, void *backend_ctx);

/** Send automatic UI refreshes to a callback separate from explicit refresh actions. */
int batterysentinel_ui_init_with_background_refresh(const batterysentinel_backend_ops_t *ops, void *backend_ctx,
                                            void (*request_background_refresh)(void *ctx));

/** Tear down UI windows, D2D/DComp resources, and tray icon cleanly. */
void batterysentinel_ui_shutdown(void);

/** Push latest merged device list snapshot to the UI. */
void batterysentinel_ui_on_devices_changed(const batterysentinel_device_view_t *devices, size_t count);

/** Show or toggle the floating battery panel anchored near (anchor_x, anchor_y) in screen px. */
void batterysentinel_ui_show_panel(int anchor_x, int anchor_y);

/** Hide the floating battery panel with exit transition. */
void batterysentinel_ui_hide_panel(void);

/** Notify UI when system light/dark theme changes (1 = dark, 0 = light). */
void batterysentinel_ui_on_theme_changed(int is_dark_mode);

/** Backend worker calls this with a finished UTF-8 diagnostic report.
 *  status is 0 on success and negative on failure. The UI copies the report. */
void batterysentinel_ui_on_diagnostics_ready(int status, const char *utf8_report, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* BATTERYSENTINEL_UI_API_H */
