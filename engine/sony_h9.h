#pragma once
#include "frame.h"

/* -1 for an incomplete/invalid reply, 0 for disconnected, 1 for connected. */
int batterysentinel_h9_connected(const uint8_t *data, size_t len);
int batterysentinel_h9_parse(const uint8_t *data, size_t len, batterysentinel_proto_reading_t *out);
int batterysentinel_h9_matches_port(const wchar_t *instance);
int batterysentinel_h9_poll(batterysentinel_proto_reading_t *out);
