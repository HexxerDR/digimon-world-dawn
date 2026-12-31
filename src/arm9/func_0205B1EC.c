#include "types.h"

/* One affine background's parameters. */
typedef struct {
    s16 matrix[4]; /* 0x00: 8.8 */
    s32 centerX;   /* 0x08 */
    s32 centerY;   /* 0x0C */
    s32 x;         /* 0x10 */
    s32 y;         /* 0x14 */
} BgAffine;

extern const s16 g_arm9_02100B08[]; /* cosine, 256 to a turn */
extern const s16 g_arm9_02100D08[]; /* sine */
extern u8 g_arm9_02170E74[2];
extern BgAffine g_arm9_02170E78[2];

/* Rotates the main screen's BG3 (DWDS rotateMainBg3). */
void func_arm9_0205B1EC(s32 angle)
{
    g_arm9_02170E74[1] = 1;
    g_arm9_02170E78[1].matrix[3] = g_arm9_02100B08[angle];
    g_arm9_02170E78[1].matrix[0] = g_arm9_02170E78[1].matrix[3];
    g_arm9_02170E78[1].matrix[2] = g_arm9_02100D08[angle];
    g_arm9_02170E78[1].matrix[1] = -g_arm9_02100D08[angle];
}
