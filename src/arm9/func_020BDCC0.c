#include "types.h"

/* ov04_021FC304: append a byte range to a buffer (len at +8, capacity at +4); size -1 means strlen. */
extern u8 data_0212CC34[];
extern u8 data_0212CC64[];

u32 sub_0201db5c(u8 *p);
void sub_02019ad4(void *, void *, s32, s32);
void func_arm9_0201A0E8(void *, const void *, s32);

void func_arm9_020BDCC0(u8 *buf, const u8 *data, s32 size)
{
    if (data == 0 || size == 0) {
        return;
    }
    if (size == -1) {
        size = sub_0201db5c((u8 *)data);
    }
    if (*(s32 *)(buf + 8) + size > *(s32 *)(buf + 4)) {
        sub_02019ad4(data_0212CC64, data_0212CC34, 0, 0x40);
    }
    func_arm9_0201A0E8(*(u8 **)buf + *(s32 *)(buf + 8), data, size);
    *(s32 *)(buf + 8) += size;
}
