#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x68];
    u16 h68;
    u8 pad6a[0x1e];
    s32 w88;
} Obj020E1470;

extern s32 func_arm9_020CC8C4(void);
extern s32 func_arm9_0202EAFC(s32);
extern void func_arm9_0202EA00(s32);
extern void sub_020d9ac4(void);

void func_arm9_020E1470(Obj020E1470 *o)
{
    s32 f;

    f = 0;
    if (func_arm9_020CC8C4() != 0) {
        if ((o->h68 & 0xf) == 0) {
            if (func_arm9_0202EAFC(72) == 0) {
                func_arm9_0202EA00(72);
                f = 1;
            }
        }
    } else {
        if ((o->h68 & 0xf) == 1) {
            if (func_arm9_0202EAFC(72) == 0) {
                func_arm9_0202EA00(72);
                f = 1;
            }
        }
    }
    if (func_arm9_0202EAFC(0xc49) != 0) {
        if (func_arm9_0202EAFC(73) == 0) {
            func_arm9_0202EA00(73);
            f = 1;
        }
        if (o->w88 == 0) {
            if (func_arm9_0202EAFC(78) == 0) {
                func_arm9_0202EA00(78);
                f = 1;
            }
        } else if (o->w88 == 1) {
            if (func_arm9_0202EAFC(79) == 0) {
                func_arm9_0202EA00(79);
                f = 1;
            }
        }
    } else {
        if (func_arm9_0202EAFC(71) == 0) {
            func_arm9_0202EA00(71);
            f = 1;
        }
        if (o->w88 == 0) {
            if (func_arm9_0202EAFC(76) == 0) {
                func_arm9_0202EA00(76);
                f = 1;
            }
        } else if (o->w88 == 1) {
            if (func_arm9_0202EAFC(77) == 0) {
                func_arm9_0202EA00(77);
                f = 1;
            }
        } else if (o->w88 == 2) {
            if (func_arm9_0202EAFC(74) == 0) {
                func_arm9_0202EA00(74);
                f = 1;
            }
        } else if ((u32)(o->w88 - 3) <= 1) {
            if (func_arm9_0202EAFC(75) == 0) {
                func_arm9_0202EA00(75);
                f = 1;
            }
        }
    }
    if (f != 0) {
        sub_020d9ac4();
    }
}
