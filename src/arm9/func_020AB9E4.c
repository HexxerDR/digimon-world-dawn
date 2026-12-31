#include "types.h"

typedef struct Hc5Obj {
    s32 f00;
    u8 p04[0x9c - 0x04];
    s32 f9c;
    u8 pa0[0xac - 0xa0];
    s32 fac;
    s32 fb0;
    s32 fb4;
    s32 fb8;
    u8 pbc[0x10c - 0xbc];
    s32 f10c;
} Hc5Obj;

extern u8 g_arm9_0212AC14[];

s32 sub_020b1c18(void);
void sub_020aa5bc(u8 *, s32);
void sub_020aa7d0(u8 *);

void func_arm9_020AB9E4(Hc5Obj *o)
{
    u32 t;
    u32 x;

    t = (u32)sub_020b1c18();
    if (o->f00 == -1) {
        return;
    }
    if (o->fb8 > 0 && (u32)(t - o->fac) > 0x2710) {
        if (o->fb8 >= 4) {
            o->fb8 = 0;
            ((void (*)(s32, void *, s32))o->f9c)(5, g_arm9_0212AC14, o->f10c);
            return;
        }
        sub_020aa5bc((u8 *)o, 3);
        o->fb8++;
    } else if (o->fb4 != 0 && (u32)(t - o->fac) > 0x2710) {
        sub_020aa5bc((u8 *)o, 1);
    } else {
        x = o->fac;
        if (!((t - x) <= 0xea60 && x != 0 && t >= x)) {
            sub_020aa5bc((u8 *)o, 0);
        }
    }
    if ((u32)(t - o->fb0) > 0x4e20) {
        sub_020aa7d0((u8 *)o);
    }
}
