#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u16 h0;
    s32 w4;
} E02061FF0;

typedef struct {
    s32 w0;
    s32 w4;
} E02061FF0b;

typedef struct {
    u16 h0;
    u16 h2;
    u32 w4;
} T02061FF0;

extern T02061FF0 g_arm9_020FEDDC[];
extern E02061FF0 g_arm9_02174DC0[];
extern E02061FF0b g_arm9_02174DC4[];
extern s8 g_arm9_0217E684[];
extern u8 g_arm9_0212513C[];
extern void sub_0204cba0(u16, u16, s32);
extern s32 sub_0208031c_r(s32 *, u8 *, s32);

void func_arm9_02061FF0(s32 a, s32 b)
{
    s32 idx = g_arm9_020FEDDC[a].h0;
    if (g_arm9_02174DC4[idx].w0 == 0 && g_arm9_0217E684[idx] == 0) {
        g_arm9_02174DC0[idx].h0 = sub_0208031c_r(&g_arm9_02174DC0[idx].w4, g_arm9_0212513C, idx);
    }
    sub_0204cba0(b * 16 + 0xa00, 0x10, g_arm9_02174DC4[idx].w0);
    g_arm9_0217E684[idx]++;
}
