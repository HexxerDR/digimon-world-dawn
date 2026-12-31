#include "types.h"

extern u8 g_arm9_0217EA10[];
extern u8 g_arm9_0217EB74[];

void sub_0207ad14(s32);
void sub_0207ac54(s32);
u8 *sub_0204fbdc(u8);
void sub_0204fe74(u8, s16, s16, s16, s16, s32);
void sub_02051bc4(u8 *);
void sub_0201a154(u8 *, s32, s32);

void func_arm9_0207332C(void)
{
    u8 *r4;
    u16 flags;
    s32 w;
    u8 *rec;

    r4 = g_arm9_0217EB74;
    if ((g_arm9_0217EA10[0x165] & 1) == 0) {
        return;
    }
    if (*(u16 *)(r4 + 0x14) & 1) {
        w = *(s32 *)(r4 + 8);
        if (w != -1) {
            sub_0207ad14(w);
        }
    } else {
        w = *(s32 *)(r4 + 8);
        if (w != -1) {
            sub_0207ac54(w);
        }
    }
    rec = sub_0204fbdc(r4[0]);
    sub_0204fe74(r4[0], 0, 0, *(s16 *)(rec + 0x12), *(s16 *)(rec + 0x14), 0);
    if (*(s16 *)(r4 + 0x2e) != 0 && *(s16 *)(r4 + 0x30) != 0) {
        sub_02051bc4(r4 + 0x1c);
        sub_0201a154(r4 + 0x1c, 0, 0x28);
    }
    if (*(s16 *)(r4 + 0xe) != -1 && *(s16 *)(r4 + 0x56) != 0 && *(s16 *)(r4 + 0x58) != 0) {
        sub_02051bc4(r4 + 0x44);
        sub_0201a154(r4 + 0x44, 0, 0x28);
    }
    sub_0201a154(r4, 0, 0x6c);
}

