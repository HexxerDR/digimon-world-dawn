#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    u8 pad6[8];
    s16 he;
    u8 pad10[2];
    s16 h12;
    u16 h14;
    u8 pad16[2];
    s32 w18;
} Cur73160;

typedef struct {
    s16 pad0[0x9];
    s16 h12;
} Ent73160;

extern u8 g_arm9_0217EA10[];
extern Cur73160 g_arm9_0217EB74;
extern s32 sub_020743d4(void *);
extern Ent73160 *sub_0204fbdc(u8);
extern void sub_0203d86c(s32, s32, void *, s32);
extern u16 *sub_0204a05c(s32);
extern void sub_02051724(u8, s32, s16, s32, s32, s32, s32, s32, s32);

void func_arm9_02073160(s32 a, s32 b)
{
    Cur73160 *g = &g_arm9_0217EB74;
    u16 *buf;
    s32 w;

    if ((g_arm9_0217EA10[0x165] & 1) == 0) {
        return;
    }
    if (a != 0) {
        g->w18 = a;
    }
    w = g->he = 0;
    if (b != -1) {
        buf = sub_0204a05c(8);
        buf[0] = 0x55;
        sub_0203d86c(b, 3, buf + 1, 0);
        w = sub_020743d4(buf);
        g->he = b;
    }
    g->h2 = (sub_0204fbdc(g->b0)->h12 - (w + 15)) / 2;
    sub_02051724(g->b0, g->h2, g->h4, 0xb, 2, g->w18, g->h12 + 1 + 0x10000, 2, (u16)(g->h14 | 0x80));
    if (b == -1) {
        return;
    }
    sub_02051724(g->b0, g->h2 + 0xf, g->h4, w, 2, (s32)buf, g->h12 + 0x17 + 0x10000, 2, (u16)(g->h14 | 0x80));
}
