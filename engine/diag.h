#ifndef BATTERYSENTINEL_DIAG_H
#define BATTERYSENTINEL_DIAG_H

#include <stddef.h>
#include <wchar.h>

#include "batterysentinel_core.h"

typedef struct batterysentinel_diag_opts {
    const wchar_t *brand_hint;
    const wchar_t *model_hint;
    int conn_hint;
    int kind;
    int ble_listen_ms;
} batterysentinel_diag_opts_t;

struct batterysentinel_hid_info;
struct batterysentinel_bt_battery;

/* Same read-only probe and formatter for CLI and pre-enumerated UI devices. */
int batterysentinel_probe_write_tb(const batterysentinel_probe_opts_t *opts, batterysentinel_textbuf_t *tb,
                          const struct batterysentinel_hid_info *ifaces, size_t n,
                          const struct batterysentinel_bt_battery *bts, size_t bt_n);
void batterysentinel_agent_redact_names(struct batterysentinel_hid_info *it);

/* Cached state only. Diagnostics must never trigger a protocol poll. */
int batterysentinel_diag_cache_ready(const batterysentinel_engine_t *eng, size_t *loaded_rules);
const char *batterysentinel_diag_power_name(batterysentinel_power_state_t state);
void batterysentinel_diag_os_version(unsigned long *major, unsigned long *minor, unsigned long *build);

/** Pure hint matcher: brand is case-insensitive substring; model words need >= 3 chars. */
int batterysentinel_diag_hint_matches(const wchar_t *manufacturer, const wchar_t *product,
                             const wchar_t *brand_hint, const wchar_t *model_hint);

int batterysentinel_engine_collect_diagnostics(batterysentinel_engine_t *eng,
                                      const batterysentinel_diag_opts_t *opts,
                                      char *buf,
                                      size_t cap);

#endif
