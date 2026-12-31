#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b4824(void *, s32, void *, s32, void *, void *, void *);
s32 sub_0201a108(u8 *, u8 *, s32);
extern u8 data_0212B8A4[];
extern u8 data_0212B8BC[];
extern u8 data_0212B8C8[];
extern u8 data_0212B8D4[];
extern u8 data_0212B8E0[];

typedef struct {
    u8 *data;
    s32 f04;
    s32 size;
    s32 pos;
} ReadBufS;

/* reads from a buffer through sub_020b4824 in chunks, consumes the data and updates size and position */
s32 func_arm9_020B4268(void *ctx, s32 sb, ReadBufS *buf, s32 *out, s32 p5, void *p6)
{
    s32 acc;
    s32 rem;
    s32 fb;
    u8 *base;
    s32 pos;
    s32 t1;
    s32 t2;
    s32 ret;
    s32 n;

    if (buf == 0) {
        sub_02019ad4(data_0212B8A4, data_0212B8BC, 0, 0x1b9);
    }
    acc = 0;
    fb = buf->size;
    pos = buf->pos;
    base = buf->data;
    rem = fb - pos;
    if (rem == 0) {
        return acc;
    }
    for (;;) {
        ret = sub_020b4824(ctx, sb, base + (pos + acc), rem, &t1, &t2, p6);
        if (ret != 0) {
            return ret;
        }
        n = t2;
        if (n != 0) {
            acc += n;
            rem -= n;
        }
        if (n == 0) {
            break;
        }
        if (rem == 0) {
            break;
        }
    }
    if (p5 != 0) {
        if (acc > 0) {
            sub_0201a108(base, base + acc, rem + 1);
            fb -= acc;
        }
    } else {
        pos += acc;
    }
    if (fb < 0) {
        sub_02019ad4(data_0212B8C8, data_0212B8BC, 0, 0x1de);
    }
    if (pos < 0) {
        sub_02019ad4(data_0212B8D4, data_0212B8BC, 0, 0x1df);
    }
    if (pos > fb) {
        sub_02019ad4(data_0212B8E0, data_0212B8BC, 0, 0x1e0);
    }
    buf->size = fb;
    buf->pos = pos;
    if (out != 0) {
        *out = t1;
    }
    return 0;
}
