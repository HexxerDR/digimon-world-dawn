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

extern const s16 g_arm9_02100B08[]; /* cosine, 256 to a turn */
extern const s16 g_arm9_02100D08[]; /* sine */
extern u8 g_arm9_02170E70[2];
extern BgAffines g_arm9_02170E78;

/* Rotates and scales the sub screen's BG3 (DWDS rotateSubBg3). */
void func_arm9_0205B238(s32 scale, s32 angle)
{
    s16 cosine = g_arm9_02100B08[angle];

    g_arm9_02170E70[1] = 1;
    g_arm9_02170E78.sub[1].matrix[3] = (cosine << 8) / scale;
    g_arm9_02170E78.sub[1].matrix[0] = g_arm9_02170E78.sub[1].matrix[3];
    g_arm9_02170E78.sub[1].matrix[1] = (g_arm9_02100D08[angle] << 8) / scale;
    g_arm9_02170E78.sub[1].matrix[2] = -g_arm9_02170E78.sub[1].matrix[1];
}
