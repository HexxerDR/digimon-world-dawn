#include "types.h"

extern s32 func_arm9_020537C8(s32);
extern u8 *func_arm9_02082478(s32);
extern void sub_02061ca8(s32);
extern void sub_0204f99c(s32);
extern void sub_0204f384(s32);
extern void func_arm9_020823D8(u8 *);
extern void sub_020537b4(s32);
extern s32 g_arm9_0213D900[];

void func_arm9_02038484(void)
{
    u8 *p;
    if (func_arm9_020537C8(0xc) == 0) {
        return;
    }
    p = func_arm9_02082478(g_arm9_0213D900[1]);
    if (*(s32 *)(p + 0x28) != -1) {
        sub_02061ca8(*(s32 *)(p + 0x28));
    }
    sub_0204f99c(p[0x26]);
    sub_0204f384(*(s8 *)(p + 0x27));
    func_arm9_020823D8(p);
    g_arm9_0213D900[1] = 0;
    sub_020537b4(0xc);
}
