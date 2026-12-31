#include "types.h"
#include "arm9_bb.h"

typedef struct { u16 v; u16 pad; s32 p; } Ent8d;
extern u8 g_arm9_020FEDD8[];
extern u8 g_arm9_020FEDDA[];
extern u8 g_arm9_020FEDDC[];
extern u8 g_arm9_020FEDDE[];
extern s8 g_arm9_0217E308[];
extern u32 g_arm9_02172FD8[];
extern u8 g_arm9_0217DF8C[];
extern s8 g_arm9_0217DC10[];
extern u32 g_arm9_021721F0[];
extern s8 g_arm9_0217E684[];
extern Ent8d g_arm9_02174DC0[];
extern u32 g_arm9_02171408[];
extern s32 g_arm9_0218EA0C;
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, s32);

static inline void rel(s32 p)
{
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C, p);
}

void func_arm9_02062174(s32 i)
{
    s32 p;
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    i = i * 8;
    a = *(u16 *)((u8 *)g_arm9_020FEDD8 + i);
    b = *(u16 *)((u8 *)g_arm9_020FEDDA + i);
    c = *(u16 *)((u8 *)g_arm9_020FEDDC + i);
    d = *(u16 *)((u8 *)g_arm9_020FEDDE + i);
    g_arm9_0217E308[a]--;
    if (g_arm9_0217E308[a] <= 0) {
        g_arm9_0217E308[a] = 0;
        p = g_arm9_02172FD8[a];
        if (p != 0) {
            rel(p);
            g_arm9_02172FD8[a] = 0;
            g_arm9_0217DF8C[a] = 0xff;
        }
    }
    g_arm9_0217DC10[b]--;
    if (g_arm9_0217DC10[b] <= 0) {
        g_arm9_0217DC10[b] = 0;
        p = g_arm9_021721F0[b];
        if (p != 0) {
            rel(p);
            g_arm9_021721F0[b] = 0;
        }
    }
    g_arm9_0217E684[c]--;
    if (g_arm9_0217E684[c] <= 0) {
        g_arm9_0217E684[c] = 0;
        p = g_arm9_02174DC0[c].p;
        if (p != 0) {
            rel(p);
            g_arm9_02174DC0[c].p = 0;
            g_arm9_02174DC0[c].v = 0;
        }
    }
    if (d != 0xffff && (p = g_arm9_02171408[d]) != 0) {
        rel(p);
        g_arm9_02171408[d] = 0;
    }
}
