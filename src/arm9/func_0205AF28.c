#include "types.h"
#include "arm9_d.h"
#include "nitro_hwreg.h"

/* One affine background's parameters. */
typedef struct {
    s16 matrix[4]; /* 0x00: 8.8 */
    s32 centerX;   /* 0x08 */
    s32 centerY;   /* 0x0C */
    s32 x;         /* 0x10 */
    s32 y;         /* 0x14 */
} BgAffine;

extern u8 g_arm9_02170E74[2];
extern BgAffine g_arm9_02170E78[2];
extern void sub_0200287c(u32, s32 *, s32, s32, s32, s32);

/* DWDS flushMainBgAffine */
void func_arm9_0205AF28(void)
{
    s32 matrix[4];

    if (g_arm9_02170E74[0] != 0) {
        g_arm9_02170E74[0] = 0;
        matrix[0] = g_arm9_02170E78[0].matrix[0] << 4;
        matrix[1] = g_arm9_02170E78[0].matrix[1] << 4;
        matrix[2] = g_arm9_02170E78[0].matrix[2] << 4;
        matrix[3] = g_arm9_02170E78[0].matrix[3] << 4;
        sub_0200287c(REG_BG2PA_ADDR, matrix, g_arm9_02170E78[0].centerX, g_arm9_02170E78[0].centerY,
                     g_arm9_02170E78[0].x, g_arm9_02170E78[0].y);
    }
    if (g_arm9_02170E74[1] != 0) {
        g_arm9_02170E74[1] = 0;
        matrix[0] = g_arm9_02170E78[1].matrix[0] << 4;
        matrix[1] = g_arm9_02170E78[1].matrix[1] << 4;
        matrix[2] = g_arm9_02170E78[1].matrix[2] << 4;
        matrix[3] = g_arm9_02170E78[1].matrix[3] << 4;
        sub_0200287c(REG_BG3PA_ADDR, matrix, g_arm9_02170E78[1].centerX, g_arm9_02170E78[1].centerY,
                     g_arm9_02170E78[1].x, g_arm9_02170E78[1].y);
    }
}
