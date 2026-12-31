#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u16 h0;
    s32 w4;
} E0206208C;

typedef struct {
    s32 w0;
    s32 w4;
} E0206208Cb;

typedef struct {
    u16 h0;
    u16 h2;
    u32 w4;
} T0206208C;

extern T0206208C g_arm9_020FEDDC[];
extern E0206208C g_arm9_02174DC0[];
extern E0206208Cb g_arm9_02174DC4[];
extern s8 g_arm9_0217E684[];
extern u8 g_arm9_02125150[];
extern void sub_0204cbb4(u16, u16, s32);
extern s32 sub_0208031c_r(s32 *, u8 *, s32);

void func_arm9_0206208C(s32 a, s32 b)
{
    s32 idx = g_arm9_020FEDDC[a].h0;
    if (g_arm9_02174DC4[idx].w0 == 0 && g_arm9_0217E684[idx] == 0) {
        g_arm9_02174DC0[idx].h0 = sub_0208031c_r(&g_arm9_02174DC0[idx].w4, g_arm9_02125150, idx);
    }
    sub_0204cbb4(b * 16 + 0xa00, 0x10, g_arm9_02174DC4[idx].w0);
    g_arm9_0217E684[idx]++;
}

