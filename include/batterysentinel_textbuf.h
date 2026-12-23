#ifndef BATTERYSENTINEL_TEXTBUF_H
#define BATTERYSENTINEL_TEXTBUF_H

#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct batterysentinel_textbuf {
    char *buf;
    size_t cap;
    size_t len;
    int truncated;
    FILE *fp;
} batterysentinel_textbuf_t;

static inline void batterysentinel_tb_init(batterysentinel_textbuf_t *tb, char *buf, size_t cap, FILE *fp) {
    if (!tb) return;
    tb->buf = buf;
    tb->cap = cap;
    tb->len = 0;
    tb->truncated = 0;
    tb->fp = fp;
    if (buf && cap) buf[0] = '\0';
}

static inline int batterysentinel_tb_vprintf(batterysentinel_textbuf_t *tb, const char *fmt, va_list ap) {
    if (!tb || !fmt) return -1;
    va_list copy;
    va_copy(copy, ap);
    int n = vsnprintf(NULL, 0, fmt, copy);
    va_end(copy);
    if (n < 0) return -1;
    if (tb->fp) {
        va_list out;
        va_copy(out, ap);
        int rc = vfprintf(tb->fp, fmt, out);
        va_end(out);
        if (rc > 0) tb->len += (size_t)rc;
        return rc < 0 ? -1 : rc;
    }
    if (!tb->buf || tb->cap == 0) {
        tb->truncated = 1;
        return n;
    }
    size_t avail = tb->len < tb->cap ? tb->cap - tb->len : 0;
    if (avail > 0) {
        va_list out;
        va_copy(out, ap);
        int wrote = vsnprintf(tb->buf + tb->len, avail, fmt, out);
        va_end(out);
        if (wrote > 0) {
            size_t add = (size_t)wrote < avail ? (size_t)wrote : avail - 1u;
            tb->len += add;
            tb->buf[tb->len] = '\0';
        }
    }
    if ((size_t)n >= avail) tb->truncated = 1;
    return n;
}

static inline int batterysentinel_tb_printf(batterysentinel_textbuf_t *tb, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int rc = batterysentinel_tb_vprintf(tb, fmt, ap);
    va_end(ap);
    return rc;
}

#ifdef __cplusplus
}
#endif
#endif
