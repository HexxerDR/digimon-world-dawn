#include "types.h"
#include "nitro_hwreg.h"

extern void sub_02286f10(void *, s32);
extern void sub_0201a154(void *, s32, s32);
extern void sub_02058898(s32, s32, s32, void *);
extern void sub_020588f8(s32);
extern void sub_02058840(void);
extern void sub_020588d4(s32, s32);
extern void sub_020586dc(void);
extern s32 sub_02058700(void);
extern u8 g_021357C8[];
extern u8 g_02296DF8[];
extern u8 g_02135A50[];
extern u8 g_02135A58[];

s32 func_ov08_0228BC44(u8 *o)
{
    s32 idx;
    u16 i;
    s32 n;
    s16 v;
    u8 *src;
    u8 *p;

    if (o[0xE7] == 0) {
        *(u16 *)REG_POWCNT_ADDR &= ~0x8000;
        sub_02286f10(o, 1);
        sub_0201a154(g_02296DF8, 0xFF, 0x20);

        i = 0;
        for (;;) {
            v = *(s16 *)(g_021357C8 + *(s32 *)(o + 0x7C) * 0x164 + i * 2 + 0x290);
            if (v == 0xFFFF) {
                break;
            }
            ((u16 *)g_02296DF8)[i] = v;
            i++;
            if (i >= 8) {
                break;
            }
        }

        sub_02058898(1, 1, 8, g_02296DF8);
        idx = *(s32 *)(o + 0x7C);
        sub_020588f8(*(s32 *)((u8 *)g_02135A50 + idx * 0x164));
        sub_02058840();
        sub_020588d4(10, 10);
        sub_020586dc();
        o[0xE7] = 1;
    } else if (o[0xE7] == 1 && sub_02058700() == 1) {
        sub_02286f10(o, 0);
        *(u16 *)REG_POWCNT_ADDR |= 0x8000;
        __memcpy(g_02135A58 + *(s32 *)(o + 0x7C) * 0x164, g_02296DF8, 0x12);
        return 1;
    }
    return 0;
}
