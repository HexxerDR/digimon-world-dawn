#include "types.h"
#include "nitro_hwreg.h"

typedef struct {
    s16 m[4];
    long f08;
    long f0C;
    long f10;
    long f14;
} Rec_02170E78;

extern u8 g_arm9_02170E70[2];
/* Defined here: the ROM reaches the second array through the first one's literal (+0x30), which CodeWarrior
   does only for objects defined in the same file (docs/RECIPES.md). They belong to this function's original file. */
Rec_02170E78 g_arm9_02170E78[2] = {0};
Rec_02170E78 g_arm9_02170EA8[2] = {0};
extern void sub_0200287c(u32, s32 *, s32, s32, s32, s32);

void func_arm9_0205B040(void)
{
    s32 matrix[4];

    if (g_arm9_02170E70[0] != 0) {
        g_arm9_02170E70[0] = 0;
        matrix[0] = g_arm9_02170EA8[0].m[0] * 0x10;
        matrix[1] = g_arm9_02170EA8[0].m[1] * 0x10;
        matrix[2] = g_arm9_02170EA8[0].m[2] * 0x10;
        matrix[3] = g_arm9_02170EA8[0].m[3] * 0x10;
        sub_0200287c(REG_DB_BG3PA_ADDR, matrix, g_arm9_02170EA8[0].f08, g_arm9_02170EA8[0].f0C, g_arm9_02170EA8[0].f10,
                     g_arm9_02170EA8[0].f14);
    }
    if (g_arm9_02170E70[1] != 0) {
        g_arm9_02170E70[1] = 0;
        matrix[0] = g_arm9_02170EA8[1].m[0] * 0x10;
        matrix[1] = g_arm9_02170EA8[1].m[1] * 0x10;
        matrix[2] = g_arm9_02170EA8[1].m[2] * 0x10;
        matrix[3] = g_arm9_02170EA8[1].m[3] * 0x10;
        sub_0200287c(REG_DB_BG3PA_ADDR, matrix, g_arm9_02170EA8[1].f08, g_arm9_02170EA8[1].f0C, g_arm9_02170EA8[1].f10,
                     g_arm9_02170EA8[1].f14);
    }
}




