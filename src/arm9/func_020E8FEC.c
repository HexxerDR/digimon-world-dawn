#include "types.h"
typedef struct { s32 w[5]; } S020E8FEC;
extern u8 g_arm9_02135A50[];
extern u8 g_arm9_021391FC[];
extern u8 g_arm9_021393DC[];
extern s32 func_arm9_020E905C(u8 *, u8 *, u8 *, S020E8FEC, s32, s32, s32);
s32 func_arm9_020E8FEC(S020E8FEC s, s32 a, s32 b, s32 c)
{
    return func_arm9_020E905C(g_arm9_02135A50, g_arm9_021391FC, g_arm9_021393DC, s, a, b, c);
}
