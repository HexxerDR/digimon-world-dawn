#include "types.h"

/* ov04_021FC268: drop size bytes at offset from a buffer (len at +8), offset -1 means the tail. */
extern u8 data_0212CC34[];
extern u8 data_0212CC1C[];
extern u8 data_0212CC40[];

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_0201a108(u8 *, u8 *, s32);

void func_arm9_020BDC24(u8 *buf, s32 offset, s32 size)
{
    if (offset == -1) {
        offset = *(s32 *)(buf + 8) - size;
    }
    if (offset > *(s32 *)(buf + 8)) {
        sub_02019ad4(data_0212CC1C, data_0212CC34, 0, 0x4f);
    }
    if (size > *(s32 *)(buf + 8) - offset) {
        sub_02019ad4(data_0212CC40, data_0212CC34, 0, 0x50);
    }
    sub_0201a108(*(u8 **)buf + offset, *(u8 **)buf + offset + size,
                 *(s32 *)(buf + 8) - offset - size);
    *(s32 *)(buf + 8) -= size;
}
