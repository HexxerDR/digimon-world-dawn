#include "types.h"

// DWCi_Http_AddPostItem (NitroDWC auth_http; hgss template)

typedef struct {
    char *base;
    char *pos;
    char *end;
} NasHttpBuffer;

typedef struct {
    u8 pad[0x19f0];
    s32 postFieldCount;     // 0x19f0
    NasHttpBuffer request;  // 0x19f4
} NasHttp;

s32 sub_0209b6b0(const void *a, s32 b, char *c, s32 d);
s32 sub_0201db5c(const char *p);
s32 sub_020991a8(NasHttp *self, NasHttpBuffer *q, s32 n);
s32 sub_020048ec(char *a, s32 b, const char *c, const char *d);
extern char data_021298AC[];
extern char data_021298B0[];

s32 func_arm9_020993C0(NasHttp *http, const char *label, const void *value, s32 len)
{
    s32 n, f, l, total, remain;
    NasHttpBuffer *b = &http->request;
    char *format = http->postFieldCount == 0 ? data_021298AC : data_021298B0;
    http->postFieldCount++;
    n = sub_0209b6b0(value, len, 0, 0);
    f = sub_0201db5c(format);
    l = sub_0201db5c(label);
    total = (f - 2) + l + n;
    remain = b->end - b->pos;
    if (total > remain) {
        if (!sub_020991a8(http, b, total - remain + 1)) {
            return 1;
        }
        remain = b->end - b->pos;
    }
    b->pos += sub_020048ec(b->pos, remain, format, label);
    if (sub_0209b6b0(value, len, b->pos, b->end - b->pos - 1) < 0) {
        return 1;
    }
    b->pos += n;
    *b->pos = 0;
    return 0;
}
