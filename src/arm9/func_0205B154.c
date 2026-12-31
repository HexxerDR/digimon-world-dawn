#include "types.h"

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

/* Scrolls the main screen's BG3 (DWDS scrollMainBg3). */
void func_arm9_0205B154(s32 x, s32 y)
{
    g_arm9_02170E74[1] = 1;
    g_arm9_02170E78[1].x = -x;
    g_arm9_02170E78[1].y = -y;
}
