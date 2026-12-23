#ifndef BATTERYSENTINEL_USER_RULES_H
#define BATTERYSENTINEL_USER_RULES_H

#include <stddef.h>
#include <stdint.h>

#include "frame.h"
#include "prototable.h"
#include "../core/hid_enum.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BATTERYSENTINEL_MAX_USER_RULES 32

typedef enum batterysentinel_rule_checksum {
    RULE_CKSUM_NONE = 0,
    RULE_CKSUM_XOR_ALL,
    RULE_CKSUM_COMPX_55,
    RULE_CKSUM_SUM_MOD256
} batterysentinel_rule_checksum_t;

typedef enum batterysentinel_rule_batt_mode {
    RULE_BATT_PERCENT = 0,
    RULE_BATT_STEP10,
    RULE_BATT_STEP5,
    RULE_BATT_SCALE255,
    RULE_BATT_MV_BE,
    RULE_BATT_MV_LE
} batterysentinel_rule_batt_mode_t;

typedef struct batterysentinel_user_rule {
    char section[64];
    wchar_t name[64];
    wchar_t brand[32];

    uint16_t vid;
    uint16_t pid;        /**< 0xFFFF = wildcard */
    uint16_t usage_page; /**< 0 = any */
    uint16_t usage;      /**< 0 = any */
    int16_t interface_num; /**< -1 = any */

    batterysentinel_device_kind_t kind;
    batterysentinel_conn_kind_t conn;
    int is_auto;

    /* Mode A: Built-in protocol template (VAR_NONE if Mode B) */
    batterysentinel_proto_variant_t template_variant;

    /* Mode B: Custom byte-level protocol rule */
    batterysentinel_tx_kind_t tx;
    uint8_t req[96];
    size_t req_hex_len;
    size_t req_len;      /**< 0 = auto device report length */
    uint8_t checksum_kind;
    uint8_t resp_head[16];
    size_t resp_head_len;
    uint8_t resp_mask[16];
    size_t resp_mask_len;
    int batt_offset;     /**< -1 if invalid */
    uint8_t batt_mode;
    int chg_offset;      /**< -1 if unused */
    uint8_t chg_mask;
    int chg_eq;          /**< >= 0 to match exact byte, else test bitmask */
} batterysentinel_user_rule_t;

/** Map built-in variant enum <-> short config template name (e.g. "compx_a"). */
const char *batterysentinel_variant_to_template_name(batterysentinel_proto_variant_t v);
batterysentinel_proto_variant_t batterysentinel_template_name_to_variant(const char *name);

/** At capacity explicit user rules take priority across both INI files. */
void batterysentinel_user_rules_append(batterysentinel_user_rule_t *out, size_t *count, size_t max_rules,
                              const batterysentinel_user_rule_t *cur);

/** Parse multi-section INI rule text in memory into `out[0..max_rules-1]`. */
size_t batterysentinel_user_rules_parse_text(const wchar_t *ini_text,
                                    batterysentinel_user_rule_t *out,
                                    size_t max_rules);

/** Load rules from UTF-16/ANSI/UTF-8 INI file path. Returns count loaded. */
size_t batterysentinel_user_rules_load_file(const wchar_t *ini_path,
                                   batterysentinel_user_rule_t *out,
                                   size_t max_rules);

/** Check whether a user rule matches an enumerated HID interface. */
int batterysentinel_user_rule_matches_iface(const batterysentinel_user_rule_t *r,
                                   const batterysentinel_hid_info_t *info);

/** Build outgoing request buffer for a custom byte rule (`out_len` receives final packet length). */
int batterysentinel_user_rule_build_req(const batterysentinel_user_rule_t *r,
                               size_t iface_report_len,
                               uint8_t *out_buf,
                               size_t out_cap,
                               size_t *out_len);

/** Parse a raw HID response buffer according to custom byte rule `r`. */
int batterysentinel_user_rule_parse_reply(const batterysentinel_user_rule_t *r,
                                 const uint8_t *buf,
                                 size_t len,
                                 batterysentinel_proto_reading_t *out);

/**
 * Execute rule `r` against live HID interface `info`.
 * Optionally captures first received raw packet into `raw_reply_out` / `raw_reply_len`.
 * Returns 1 if a valid reading was produced, 0 otherwise.
 */
int batterysentinel_user_rule_query_iface(const batterysentinel_user_rule_t *r,
                                 const batterysentinel_hid_info_t *info,
                                 uint32_t listen_ms,
                                 batterysentinel_proto_reading_t *out,
                                 uint8_t *raw_reply_out,
                                 size_t raw_reply_cap,
                                 size_t *raw_reply_len);

/** Format one user rule struct back into a canonical `[Section]` INI block. */
int batterysentinel_user_rule_format_ini(const batterysentinel_user_rule_t *r, wchar_t *out, size_t out_cap);

/** Save/upsert one `[Section]` INI rule block into `ini_path`. Returns 0 on success. */
int batterysentinel_user_rules_save_section(const wchar_t *ini_path, const wchar_t *rule_text);

#ifdef __cplusplus
}
#endif

#endif /* BATTERYSENTINEL_USER_RULES_H */
