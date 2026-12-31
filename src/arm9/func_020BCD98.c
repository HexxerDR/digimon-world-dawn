#include "types.h"

/* ov04_021FB3DC: null-checked string copy of len bytes, then NUL-terminates the last byte. */
extern u8 data_0212CB24[];
extern u8 data_0212CA30[];
extern u8 data_0212CB34[];

void sub_02019ad4(void *, void *, s32, s32);
void sub_0201dc40(void *, void *, s32);

void func_arm9_020BCD98(u8 *dst, u8 *src, u32 len)
{
    if (dst == 0) {
        sub_02019ad4(data_0212CB24, data_0212CA30, 0, 0x2f);
    }
    if (src == 0) {
        sub_02019ad4(data_0212CB34, data_0212CA30, 0, 0x30);
    }
    sub_0201dc40(dst, src, len);
    {
        u8 *end = dst + len;
        end[-1] = 0;
    }
}
