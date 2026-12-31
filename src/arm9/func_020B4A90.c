#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
void *sub_0209b9f8(void *, s32);
void sub_020bc8a8(u32 *, void *);
extern u8 data_0212B8A4[];
extern u8 data_0212B8BC[];
extern u8 data_0212B940[];

typedef struct {
    u8 *data;
    s32 cap;
    s32 len;
} StrBufS;

/* appends one byte, growing the buffer by 0x800 when full; a failed grow reports and returns 1 */
s32 func_arm9_020B4A90(u32 *ctx, StrBufS *buf, u8 c)
{
    s32 len;
    s32 cap;
    u8 *data;

    if (buf == 0) {
        sub_02019ad4(data_0212B8A4, data_0212B8BC, 0, 0x25);
    }
    len = buf->len;
    cap = buf->cap;
    data = buf->data;
    if (cap == len) {
        cap = cap + 0x800;
        data = (u8 *)sub_0209b9f8(data, cap + 1);
        if (data == 0) {
            sub_020bc8a8(ctx, data_0212B940);
            return 1;
        }
    }
    data[len] = c;
    data[len + 1] = 0;
    buf->len = buf->len + 1;
    buf->cap = cap;
    buf->data = data;
    return 0;
}
