#include "types.h"
#include "arm9_d.h"

extern u8 *sub_0208245c(void);
extern void sub_0202a610(s32);
extern void sub_0203e534(void);
extern void sub_0203e50c(void);
extern void sub_0203e548(void);
extern void sub_0203ebc4(u8);
extern void func_arm9_020823D8(u8 *);
extern s32 (*g_arm9_0211DA8C[])(void);
extern s32 (*g_arm9_0211DAA0[])(void);

void func_arm9_020490E4(void)
{
    u8 *o = sub_0208245c();
    s32 v;

    if (*(s32 *)(o + 0x20) != 0) {
        *(s32 *)(o + 0x20) = *(s32 *)(o + 0x20) - 1;
        return;
    }
    v = *(s32 *)(o + 0x1c);
    switch (v) {
    case 0:
        sub_0202a610(10);
        sub_0203e534();
        g_arm9_0211DA8C[*(s16 *)(o + 0x68)]();
        if (g_arm9_0211DAA0[*(s16 *)(o + 0x68)] == 0) {
            *(s32 *)(o + 0x1c) = 500;
        } else {
            *(s32 *)(o + 0x1c) = 300;
        }
        break;
    case 300:
        if (g_arm9_0211DAA0[*(s16 *)(o + 0x68)]() != 0) {
            *(s32 *)(o + 0x1c) = 10000;
        }
        break;
    case 500:
        break;
    case 10000:
        sub_0203e50c();
        *(s32 *)(o + 0x20) = 0x20;
        *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) + 1;
        break;
    case 10001:
        sub_0203e548();
        sub_0203ebc4(*(u8 *)(o + 0x6a));
        func_arm9_020823D8(o);
        break;
    }
}
