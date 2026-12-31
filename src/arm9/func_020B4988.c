#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
void *sub_0209b9f8(void *, s32);
void sub_020bc8a8(void *, void *);
void func_arm9_0201A0E8(void *, void *, s32);
extern u8 data_0212BA2C[];
extern u8 data_0212BA3C[];
extern u8 data_0212B8A4[];
extern u8 data_0212B8BC[];
extern u8 data_0212B940[];

typedef struct {
    u8 *data;
    s32 cap;
    s32 len;
} StrBufS;

/* appends n bytes from src, growing by at least 0x800 when short; a failed grow reports and returns 1 */
s32 func_arm9_020B4988(void *ctx, StrBufS *sb, u8 *src, s32 n)
{
    s32 len;
    s32 cap;
    u8 *data;

    if (src == 0) {
        sub_02019ad4(data_0212BA2C, data_0212B8BC, 0, 0x51);
    }
    if (n < 0) {
        sub_02019ad4(data_0212BA3C, data_0212B8BC, 0, 0x52);
    }
    if (sb == 0) {
        sub_02019ad4(data_0212B8A4, data_0212B8BC, 0, 0x53);
    }
    if (src == 0) {
        return 0;
    }
    len = sb->len;
    cap = sb->cap;
    data = sb->data;
    if (cap - len < n) {
        cap = cap + (n < 0x800 ? 0x800 : n);
        data = (u8 *)sub_0209b9f8(data, cap + 1);
        if (data == 0) {
            sub_020bc8a8(ctx, data_0212B940);
            return 1;
        }
    }
    func_arm9_0201A0E8(data + len, src, n);
    data[len + n] = 0;
    sb->len = sb->len + n;
    sb->cap = cap;
    sb->data = data;
    return 0;
}
