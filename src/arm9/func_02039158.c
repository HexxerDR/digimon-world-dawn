#include "types.h"

extern s32 func_arm9_020537C8(s32);
extern u8 *func_arm9_02082478(s32);
extern void sub_020391c4(s32, u8 *);
extern void sub_0202b404(s32);
extern void sub_0204f99c(s32);
extern void sub_0204f384(s32);
extern void func_arm9_020823D8(u8 *);
extern void sub_020537b4(s32);
extern s32 g_arm9_0213D900[];

void func_arm9_02039158(void)
{
    u8 *p;
    if (func_arm9_020537C8(0xe) == 0) {
        return;
    }
    p = func_arm9_02082478(g_arm9_0213D900[4]);
    sub_020391c4(p[0x28], p + 0x30);
    sub_0202b404(*(s32 *)(p + 0x2c));
    sub_0204f99c(p[0x28]);
    sub_0204f384(*(s8 *)(p + 0x26));
    func_arm9_020823D8(p);
    g_arm9_0213D900[4] = 0;
    sub_020537b4(0xe);
}
