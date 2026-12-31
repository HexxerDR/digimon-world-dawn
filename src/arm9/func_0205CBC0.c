#include "types.h"
#include "arm9_d.h"

extern s32 *sub_0205adf0(s32);
extern s32 sub_02081f10(void *, s32);
extern s32 sub_02081e68(void *, s32);
extern s32 sub_02081fb8(void *, s32);
extern s32 g_arm9_02170ED8[];
extern u8 g_arm9_02170EEC[];
extern u8 g_arm9_02170EF0[];
extern u8 g_arm9_02170EF4[];
extern u8 g_arm9_02170F1C[];
extern u8 g_arm9_02170F20[];
extern u8 g_arm9_02170F24[];
extern u8 g_arm9_02170F04[];
extern u8 g_arm9_02170F08[];
extern u8 g_arm9_02170F0C[];

void func_arm9_0205CBC0(void)
{
    s32 *p = sub_0205adf0(0x59);
    g_arm9_02170ED8[2] = sub_02081f10(g_arm9_02170EEC, p[0]);
    g_arm9_02170ED8[3] = sub_02081e68(g_arm9_02170EF0, p[1]);
    g_arm9_02170ED8[4] = sub_02081fb8(g_arm9_02170EF4, p[2]);
    p = sub_0205adf0(0x59);
    g_arm9_02170ED8[14] = sub_02081f10(g_arm9_02170F1C, p[0]);
    g_arm9_02170ED8[15] = sub_02081e68(g_arm9_02170F20, p[1]);
    g_arm9_02170ED8[16] = sub_02081fb8(g_arm9_02170F24, p[2]);
    p = sub_0205adf0(0x60);
    g_arm9_02170ED8[8] = sub_02081f10(g_arm9_02170F04, p[0]);
    g_arm9_02170ED8[9] = sub_02081e68(g_arm9_02170F08, p[1]);
    g_arm9_02170ED8[10] = sub_02081fb8(g_arm9_02170F0C, p[2]);
}
