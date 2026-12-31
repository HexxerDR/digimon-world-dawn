#include "types.h"
#include "ov00_t.h"

typedef struct { u16 id; u8 pad[6]; } Row8c;
typedef struct { s32 v; s32 p; } Ent8c;
typedef struct { u16 v; u16 pad; s32 p; } Ent8d;
extern Row8c D_020FEDD8[];
extern Row8c D_020FEDDA[];
extern Row8c D_020FEDDC[];
extern Row8c D_020FEDDE[];
extern s8 D_0217E308[];
extern s8 D_0217DC10[];
extern s8 D_0217E684[];
extern u8 D_0217DF8C[];
extern s32 D_02172FD8[];
extern s32 D_021721F0[];
extern Ent8d D_02174DC0[];
extern s32 D_02171408[];
extern s32 D_0218EA0C;
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, s32);

static inline void rel(s32 p)
{
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(D_0218EA0C, p);
}

void func_ov00_021FFC08(s32 i)
{
    s32 p;
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    i = i * 8;
    a = *(u16 *)((u8 *)D_020FEDD8 + i);
    b = *(u16 *)((u8 *)D_020FEDDA + i);
    c = *(u16 *)((u8 *)D_020FEDDC + i);
    d = *(u16 *)((u8 *)D_020FEDDE + i);
    D_0217E308[a]--;
    if (D_0217E308[a] <= 0) {
        D_0217E308[a] = 0;
        p = D_02172FD8[a];
        if (p != 0) {
            rel(p);
            D_02172FD8[a] = 0;
            D_0217DF8C[a] = 0xff;
        }
    }
    D_0217DC10[b]--;
    if (D_0217DC10[b] <= 0) {
        D_0217DC10[b] = 0;
        p = D_021721F0[b];
        if (p != 0) {
            rel(p);
            D_021721F0[b] = 0;
        }
    }
    D_0217E684[c]--;
    if (D_0217E684[c] <= 0) {
        D_0217E684[c] = 0;
        p = D_02174DC0[c].p;
        if (p != 0) {
            rel(p);
            D_02174DC0[c].p = 0;
            D_02174DC0[c].v = 0;
        }
    }
    if (d != 0xffff && (p = D_02171408[d]) != 0) {
        rel(p);
        D_02171408[d] = 0;
    }
}
