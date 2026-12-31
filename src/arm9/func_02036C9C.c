#include "types.h"
extern s32 g_arm9_0213D900[];
extern s32 func_arm9_02082478(s32);
extern void sub_0202b404(s32);
extern void sub_02061d5c(s32);
extern void sub_020662a4(s32);
extern void sub_0204f99c(s32);
extern void sub_0204f384(s32);
extern void sub_02036de8(void);
extern void func_arm9_020823D8(u8 *);

void func_arm9_02036C9C(void) {
    u8 *p = (u8 *)func_arm9_02082478(g_arm9_0213D900[4]);
    s32 i;
    sub_0202b404(*(s32 *)(p + 0x34));
    for (i = 0; i < 7; i++) {
        u16 h = ((u16 *)(p + 0x38))[i];
        if (h != 0xffff) {
            sub_02061d5c(h);
        }
    }
    sub_020662a4(((u16 *)(p + 0x38))[*(s16 *)(p + 0x5c)]);
    sub_0204f99c(p[0x30]);
    sub_0204f99c(p[0x31]);
    sub_0204f384(*(s8 *)(p + 0x2e));
    sub_0204f384(*(s8 *)(p + 0x2f));
    if ((*(u16 *)(p + 0x28) & 1) == 0) {
        sub_02036de8();
    }
    func_arm9_020823D8(p);
    g_arm9_0213D900[4] = 0;
}


