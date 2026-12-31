#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad0[0x24];
    s16 h24;
    s16 h26;
    u8 b28;
} O_020393A4;

extern void sub_0202eb88(s32);
extern void sub_0204e848(s32, s32);
extern void sub_0204e82c(s32, s32);
extern void sub_0203ab24(s32, s32);
extern void sub_02039dbc(O_020393A4 *);
extern void sub_0203a328(O_020393A4 *);
extern O_020393A4 *g_arm9_0213D914[];

void func_arm9_020393A4(void)
{
    O_020393A4 *o;
    sub_0202eb88(9);
    o = g_arm9_0213D914[1];
    o->h24 = 0;
    o->h26 = 0;
    o->b28 = 0xff;
    sub_0204e848(2, 1);
    sub_0204e82c(2, 1);
    sub_0203ab24(0, 2);
    sub_02039dbc(o);
    sub_0203a328(o);
}
