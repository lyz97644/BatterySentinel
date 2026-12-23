#ifndef BATTERYSENTINEL_POLL_SCHEDULE_H
#define BATTERYSENTINEL_POLL_SCHEDULE_H

#include <stdint.h>

#include "batterysentinel_core.h"

/* Pure scheduling state shared by the backend worker and unit tests. */
typedef struct batterysentinel_poll_schedule {
    uint64_t next_poll_ms;
    uint32_t interval_ms;
} batterysentinel_poll_schedule_t;

static inline void batterysentinel_poll_schedule_init(batterysentinel_poll_schedule_t *sched,
                                             uint64_t now_ms,
                                             uint32_t interval_ms) {
    sched->interval_ms = batterysentinel_normalize_poll_interval_ms(interval_ms);
    sched->next_poll_ms = now_ms + sched->interval_ms;
}

/* Returns 1 when the interval changed; the next deadline restarts from now. */
static inline int batterysentinel_poll_schedule_set_interval(batterysentinel_poll_schedule_t *sched,
                                                    uint64_t now_ms,
                                                    uint32_t interval_ms) {
    uint32_t normalized = batterysentinel_normalize_poll_interval_ms(interval_ms);
    if (normalized == sched->interval_ms) return 0;
    sched->interval_ms = normalized;
    sched->next_poll_ms = now_ms + normalized;
    return 1;
}

static inline uint32_t batterysentinel_poll_schedule_wait_ms(const batterysentinel_poll_schedule_t *sched,
                                                    uint64_t now_ms) {
    return now_ms < sched->next_poll_ms ? (uint32_t)(sched->next_poll_ms - now_ms) : 0u;
}

static inline void batterysentinel_poll_schedule_mark_polled(batterysentinel_poll_schedule_t *sched,
                                                    uint64_t now_ms) {
    sched->next_poll_ms = now_ms + sched->interval_ms;
}

#endif /* BATTERYSENTINEL_POLL_SCHEDULE_H */
