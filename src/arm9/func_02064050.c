#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x1e];
    u16 h1e;
    u8 pad20[4];
    u32 w24;
    u8 pad28[0x68];
    u32 w90;
    u32 w94;
    u32 w98;
    u8 pad9c[0x50];
    s32 wec;
    void *wf0;
} O02064050;

typedef struct {
    u16 a;
    u16 b;
    u32 c;
} T02064050;

extern T02064050 g_arm9_020FEDD8[];
extern u8 g_arm9_020FEDDA[];
extern u32 g_arm9_02172FD8[];
extern u32 g_arm9_021721F0[];
extern void func_02205B6C(s32);

void func_arm9_02064050(s32 a)
{
    O02064050 *o = (O02064050 *)func_arm9_02062338(a);

    o->w24 = (o->w24 & ~0xf0) | 0x50;
    o->w90 = g_arm9_02172FD8[g_arm9_020FEDD8[o->h1e].a];
    o->w94 = g_arm9_021721F0[*(u16 *)(g_arm9_020FEDDA + o->h1e * 8)];
    o->w98 = o->w94 + 10;
    func_02205B6C(a);
    o->wec = 3;
    o->wf0 = o;
}
