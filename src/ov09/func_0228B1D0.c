#include "types.h"
#include "ov09_k.h"

extern u8 g_021391FC[];
extern u8 g_02291380[];

void sub_0207ad14(void);
void sub_0204fe74(u8, s32, s32, s32, s32, u16);
void sub_0204f384(s32);
void sub_0204f99c(u8);

void func_ov09_0228B1D0(u8 *p)
{
    u16 v = *(u16 *)(p + 0x54);
    u16 idx;
    if ((v & 2) == 0) {
        return;
    }
    *(u16 *)(p + 0x54) = v & ~2;
    idx = *(u16 *)(p + 0x80);
    if (*(s32 *)(g_021391FC + idx * 0x78) != 0 && *(s32 *)(g_02291380 + 8) != 0) {
        sub_0207ad14();
    }
    sub_0204fe74(p[0x67], -1, -1, -1, -1, 0xFFFF);
    sub_0204f384((s8)p[0x57]);
    sub_0204f99c(p[0x67]);
}
