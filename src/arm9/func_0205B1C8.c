#include "types.h"

/* One affine background's parameters. */
typedef struct {
    s16 matrix[4]; /* 0x00: 8.8 */
    s32 centerX;   /* 0x08 */
    s32 centerY;   /* 0x0C */
    s32 x;         /* 0x10 */
    s32 y;         /* 0x14 */
} BgAffine;

/* BG2 and BG3 of each screen; the ROM reaches the sub screen's from the main screen's address */
typedef struct {
    BgAffine main[2]; /* 0x00 */
    BgAffine sub[2];  /* 0x30 */
} BgAffines;

extern u8 g_arm9_02170E70[2];
extern BgAffines g_arm9_02170E78;

/* Sets the center of the sub screen's BG3's rotation (DWDS setSubBg3Center). */
void func_arm9_0205B1C8(s32 x, s32 y)
{
    g_arm9_02170E70[1] = 1;
    g_arm9_02170E78.sub[1].centerX = x;
    g_arm9_02170E78.sub[1].centerY = y;
}
