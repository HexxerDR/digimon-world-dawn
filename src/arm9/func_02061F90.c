#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u16 h;
    u8 pad[6];
} E_02061F90;

extern E_02061F90 g_arm9_020FEDDA[];
extern s32 g_arm9_021721F0[];
extern s8 g_arm9_0217DC10[];
extern u8 g_arm9_02125128[];
extern void sub_0208031c(s32 *, u8 *, s32);

void func_arm9_02061F90(s32 a)
{
    u32 i = g_arm9_020FEDDA[a].h;
    if (g_arm9_021721F0[i] == 0 && g_arm9_0217DC10[i] == 0) {
        sub_0208031c(&g_arm9_021721F0[i], g_arm9_02125128, i);
    }
    g_arm9_0217DC10[i] = g_arm9_0217DC10[i] + 1;
}
