#pragma once
#include "../include/batterysentinel_capture.h"
#include "../core/hid_enum.h"

DWORD WINAPI batterysentinel_capture_run(void *arg);
int batterysentinel_capture_data_page(unsigned page);

int batterysentinel_capture_groups(batterysentinel_target_t *out, const batterysentinel_hid_info_t *hid,
                          const batterysentinel_hid_topology_t *topo, size_t n, const batterysentinel_diag_request_t *req);
int batterysentinel_capture_match(const batterysentinel_target_t *choices, int n, int category, int conn,
                         const batterysentinel_target_t *previous, int previous_n, const batterysentinel_target_t *wireless);

int batterysentinel_capture_reconnect(const batterysentinel_target_t *baseline, int n, const batterysentinel_target_t *now, int count,
                             int category, int conn, unsigned char *absent, int *removed, int *arrived);

/* Packet history and replay use the same lossless formatter. */
typedef struct batterysentinel_packet {
    struct batterysentinel_packet *next;
    size_t size;
    unsigned count;
    ULONGLONG first, last;
    unsigned char rid, source;
    unsigned char bytes[];
} batterysentinel_packet_t;
int batterysentinel_capture_packet(batterysentinel_packet_t **list, int source, const unsigned char *data,
                          size_t size, ULONGLONG ms, char *line, size_t cap);
void batterysentinel_capture_free_packets(batterysentinel_packet_t **list);
