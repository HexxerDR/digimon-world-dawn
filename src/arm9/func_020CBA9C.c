#include "types.h"
#include "arm9_cb.h"

extern u8 g_arm9_02135A50[];
extern void func_02288AF4(u8 *);
extern s32 func_02289340(void);
extern void sub_0204becc_r(s32);

typedef struct {
    u8 pad0[0x7c];
    s32 w7c;
    u8 pad80[0x57];
    u8 bd7;
    u8 bd8;
} O020CBA9C;

void func_arm9_020CBA9C(O020CBA9C *o)
{
    if (o->bd7 == 0) {
        sub_0202a610(4);
        sub_0202eb88(9);
        o->bd7 = o->bd7 + 1;
        sub_02067828();
        sub_0204becc_r(0x1f);
        func_02288AF4(g_arm9_02135A50 + o->w7c * 0x164);
        return;
    }
    if (o->bd7 == 1) {
        if (func_02289340() != 1) {
            return;
        }
        o->bd7 = o->bd7 + 1;
        return;
    }
    if (o->bd7 != 2) {
        return;
    }
    sub_02067c30();
    sub_0202a610(1);
    sub_0202a610(6);
    o->bd7 = 0;
    o->bd8 = 0;
}

