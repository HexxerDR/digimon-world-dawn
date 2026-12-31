#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x24];
    u8 b24;
    u8 pad25[9];
    s16 h2e;
    s16 h30;
} O_020DFF08;

extern u32 sub_02080abc(void);
extern s32 sub_0208117c(void);
extern s32 sub_020502a0(u8, s8);
extern s32 sub_0202bf7c(s32);
extern s32 g_arm9_cb_021FA88C[];
extern void func_arm9_020DFFC4(O_020DFF08 *);

void func_arm9_020DFF08(s32 a, s32 b)
{
    O_020DFF08 *o;
    u32 fl;
    fl = sub_02080abc();
    o = (O_020DFF08 *)func_arm9_02082478(g_arm9_cb_021FA88C[1]);
    if ((fl & 1) != 0 || sub_0202bf7c(sub_020502a0(o->b24, 0)) != 0) {
        o->h30 = b - 2;
        return;
    }
    if (sub_0208117c() != 0) {
        if (a > 1) {
            o->h30 = a - 2;
            return;
        }
    }
    if ((fl & 2) != 0 || sub_0202bf7c(sub_020502a0(o->b24, 1)) != 0) {
        o->h30 = 0x270f;
        return;
    }
    if (a > 1) {
        o->h2e = a - 2;
        func_arm9_020DFFC4(o);
    }
}


