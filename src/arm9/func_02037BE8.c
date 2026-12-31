#include "types.h"

extern s32 func_arm9_020537C8(s32);
extern u8 *func_arm9_02082478(s32);
extern void sub_0202b404(s32);
extern void sub_02061d5c(s32);
extern void sub_0204f99c(s32);
extern void sub_0204f384(s32);
extern void sub_0204f25c(s32);
extern void sub_0204d044(s32);
extern void func_arm9_020823D8(u8 *);
extern void sub_020537b4(s32);
extern s32 g_arm9_0213D900[];

void func_arm9_02037BE8(void)
{
    u8 *p;
    s32 i;
    s32 j;
    u8 *q;

    if (func_arm9_020537C8(0xd) == 0) {
        return;
    }
    p = func_arm9_02082478(g_arm9_0213D900[2]);
    sub_0202b404(*(s32 *)(p + 0x5c));
    q = p;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (((s32 *)(q + 0x38))[j] != -1) {
                sub_02061d5c(((s32 *)(q + 0x38))[j]);
            }
        }
        q += 0xc;
    }
    sub_0204f99c(p[0x21]);
    sub_0204f99c(p[0x22]);
    sub_0204f99c(p[0x23]);
    sub_0204f99c(p[0x24]);
    sub_0204f384(*(s8 *)(p + 0x20));
    sub_0204f25c(6);
    sub_0204d044(*(s8 *)(p + 0x62));
    func_arm9_020823D8(p);
    g_arm9_0213D900[2] = 0;
    sub_020537b4(0xd);
}

