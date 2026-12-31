#include "types.h"
#include "ov12_n.h"

extern s32 g_arm9_022AB700;
extern s32 *sub_02082478(s32);
extern s32 sub_020D9AA8(void);
extern void sub_020075BC(s32, s32, s32);

void func_ov12_022A59B8(s32 unused, s32 mode) {
    s32 *p;
    s32 t;
    p = sub_02082478(g_arm9_022AB700);
    if (p == 0 || mode == 0) {
        return;
    }
    switch (mode) {
    case 1:
        t = sub_020D9AA8();
        sub_020075BC(t, p[0xA], 0x164);
        if (((s32 *)p[0xA])[1] == -1) {
            p[0x18] = 0;
        } else {
            p[0x18] = 1;
        }
        break;
    case 2:
        t = sub_020D9AA8();
        p[0x18] = 2;
        sub_020075BC(t, p[8], 4);
        break;
    }
}
