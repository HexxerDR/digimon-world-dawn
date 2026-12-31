#include "types.h"
#include "arm9_d.h"

extern u32 g_02134A40[];
extern s32 g_arm9_0211D970[];
extern void sub_0200b178(s32, s32);
extern void sub_0200b1cc(s32, s32);
extern void sub_021fec98(void);

void func_arm9_0202A610(s32 a)
{
    s32 cur;

    switch (a) {
    case 1:
    case 2:
        cur = g_02134A40[1];
        if (cur == a) {
            return;
        }
        if (cur != 0x12) {
            sub_0200b178(0, g_arm9_0211D970[cur]);
        }
        sub_0200b1cc(0, g_arm9_0211D970[a]);
        g_02134A40[1] = a;
        if (a == 1) {
            sub_021fec98();
        }
        return;
    case 0:
    case 5:
    case 0x13:
        cur = g_02134A40[3];
        if (a == 0x13) {
            a = 0x10;
        }
        if (cur == a) {
            return;
        }
        if (cur != 0x12) {
            sub_0200b178(0, g_arm9_0211D970[cur]);
        }
        sub_0200b1cc(0, g_arm9_0211D970[a]);
        g_02134A40[3] = a;
        return;
    case 3:
    case 4:
    case 6:
    case 7:
        cur = g_02134A40[2];
        if (cur == a) {
            return;
        }
        if (cur != 0x12) {
            sub_0200b178(0, g_arm9_0211D970[cur]);
        }
        sub_0200b1cc(0, g_arm9_0211D970[a]);
        g_02134A40[2] = a;
        return;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        cur = g_02134A40[5];
        if (cur == a) {
            return;
        }
        if (cur != 0x12) {
            sub_0200b178(0, g_arm9_0211D970[cur]);
        }
        sub_0200b1cc(0, g_arm9_0211D970[a]);
        g_02134A40[5] = a;
        return;
    }
}
