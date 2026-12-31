#include "types.h"

typedef struct {
    u8 pad0[0x10];
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
} T020CB6BC;

extern T020CB6BC g_arm9_0211BE44[];

void func_arm9_020CB6BC(s32 i, s16 *a, s16 *b, s16 *c, s16 *d)
{
    if (a != 0) { T020CB6BC *e = &g_arm9_0211BE44[i]; *a = e->h10; }
    if (b != 0) { T020CB6BC *e = &g_arm9_0211BE44[i]; *b = e->h12; }
    if (c != 0) { T020CB6BC *e = &g_arm9_0211BE44[i]; *c = e->h14; }
    if (d != 0) { T020CB6BC *e = &g_arm9_0211BE44[i]; *d = e->h16; }
}
