#include "types.h"

void *sub_0209ba14(s32);
void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b0aa0(s32, s32, s32);
extern u8 g_arm9_0212B380[];
extern u8 g_arm9_0212B36C[];
extern u8 g_arm9_0212B388[];
extern u8 g_arm9_0212B390[];
extern u8 g_arm9_0212B39C[];
extern u8 g_arm9_0212B378[];
extern u8 g_arm9_0212B3A8[];

typedef struct {
    s32 *list;
    s32 count;
    s32 f08;
    s32 f0c;
    s32 f10;
} ObjS;

/* constructor: validates the arguments, allocates the header and an element list of count entries filled by sub_020b0aa0 */
ObjS *func_arm9_020B0FE8(s32 sl, s32 sb, s32 a2, s32 a4, s32 a5, s32 a6)
{
    ObjS *o;
    s32 i;

    if (a4 == 0) {
        sub_02019ad4(g_arm9_0212B380, g_arm9_0212B36C, 0, 0x38);
    }
    if (a5 == 0) {
        sub_02019ad4(g_arm9_0212B388, g_arm9_0212B36C, 0, 0x39);
    }
    if (sl == 0) {
        sub_02019ad4(g_arm9_0212B390, g_arm9_0212B36C, 0, 0x3a);
    }
    if (sb == 0) {
        sub_02019ad4(g_arm9_0212B39C, g_arm9_0212B36C, 0, 0x3b);
    }
    o = (ObjS *)sub_0209ba14(0x14);
    if (o == 0) {
        sub_02019ad4(g_arm9_0212B378, g_arm9_0212B36C, 0, 0x3e);
    }
    o->list = (s32 *)sub_0209ba14(sb * 4);
    if (o->list == 0) {
        sub_02019ad4(g_arm9_0212B3A8, g_arm9_0212B36C, 0, 0x41);
    }
    for (i = 0; i < sb; i++) {
        o->list[i] = sub_020b0aa0(sl, a2, a6);
    }
    o->count = sb;
    o->f08 = a6;
    o->f10 = a5;
    o->f0c = a4;
    return o;
}
