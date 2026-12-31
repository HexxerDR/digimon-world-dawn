#include "types.h"
#include "arm9_cb.h"

typedef void (*Fn020DA294)(void *, s32);

typedef struct {
    s32 pad[4];
    s32 w10;
    s32 w14;
    Fn020DA294 f18;
} S020DA294;

extern S020DA294 g_arm9_021F81E0;
extern s32 g_arm9_0212F2E0[];
extern u8 g_arm9_0212F3D4[];
extern u8 g_arm9_0212F3DC[];

void func_arm9_020DA294(s32 v)
{
    if (g_arm9_021F81E0.f18 != 0) {
        g_arm9_021F81E0.f18(g_arm9_0212F3D4, g_arm9_0212F2E0[g_arm9_021F81E0.w10]);
    }
    g_arm9_021F81E0.w10 = v;
    if (g_arm9_021F81E0.f18 != 0) {
        g_arm9_021F81E0.f18(g_arm9_0212F3DC, g_arm9_0212F2E0[v]);
    }
}
