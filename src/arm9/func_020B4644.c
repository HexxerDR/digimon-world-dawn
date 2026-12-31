#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b0a28(s32);
s32 sub_020b4824(void *, s32, void *, s32, void *, void *, void *);
s32 sub_020b4988(void *, void *, void *, s32);
extern u8 data_0212B9B8[];
extern u8 data_0212B8BC[];
extern u8 data_0212B9DC[];

typedef struct {
    u8 pad0[8];
    s32 f08;
    u8 pad1[0x28 - 0x0c];
    s32 f28;
    u8 pad2[0x30 - 0x2c];
    s32 f30;
    s32 f34;
    s32 f38;
} SbS;

/* read loop: while the buffer is ready (f30 == f34 and f38 passes), take chunks through sub_020b4824, then finish with sub_020b4988 */
s32 func_arm9_020B4644(void *ctx, SbS *sb, u8 *buf, s32 size)
{
    s32 off;
    s32 a;
    s32 n;
    s32 ret;

    if (sb->f28 == 0) {
        sub_02019ad4(data_0212B9B8, data_0212B8BC, 0, 0xfb);
    }
    off = 0;
    if (size == 0) {
        return off;
    }
    if ((sb->f30 - sb->f34) == 0 && sub_020b0a28(sb->f38) == 0) {
        for (;;) {
            ret = sub_020b4824(ctx, sb->f08, buf + off, size, &a, &n, data_0212B9DC);
            if (ret != 0) {
                return ret;
            }
            if (n != 0) {
                off += n;
                size -= n;
            }
            if (n == 0) {
                break;
            }
            if (size == 0) {
                break;
            }
        }
    }
    if (size != 0) {
        ret = sub_020b4988(ctx, &sb->f28, buf + off, size);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}
