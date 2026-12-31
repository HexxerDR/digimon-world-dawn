#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    s32 w8;
    u16 hc;
    s16 he;
    u16 h10;
    s16 h12;
    u16 h14;
    s16 h16;
    s32 w18;
} Cur02072F30;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
    s16 h12;
} Rec02072F30;

extern s32 g_0217EA10[];
extern Cur02072F30 g_arm9_0217EB74;
extern void sub_0203d86c(s32, s32, u8 *, s32);
extern s32 sub_020743d4(void *);
extern Rec02072F30 *sub_0204fbdc(u8);
extern u16 sub_0207aaa8(u16, s32, s32, u16, u16);
extern u16 sub_0207a944(u16, s32, s32, u16, u16);
extern void sub_02051724(u8, s32, s32, s32, s32, s32, s32, s32, u16);

void func_arm9_02072F30(u8 id, u16 x, s16 y, s32 w, s16 p5, u16 p6, u16 p7, s32 p8, s32 p9)
{
    Cur02072F30 *g = &g_arm9_0217EB74;
    Rec02072F30 *rec;
    u16 buf[8];
    s32 n;

    if ((((u8 *)g_0217EA10)[0x165] & 1) != 0) {
        return;
    }
    if (p8 == 0) {
        return;
    }
    n = 0;
    g->b1 = g->b1 | 1;
    if (p9 != -1) {
        buf[0] = 0x55;
        sub_0203d86c(p9, 3, (u8 *)(buf + 1), 0);
        n = sub_020743d4(buf);
    }
    g->b0 = id;
    g->h4 = y;
    rec = sub_0204fbdc(id);
    g->h2 = (rec->h12 - (n + 15)) / 2;
    g->h10 = x;
    g->h12 = p5;
    g->h14 = w;
    g->h16 = (n + 11) * 2;
    g->w8 = -1;
    g->hc = p7;
    if (p6 != 0xffff) {
        if (g->h14 & 1) {
            g->w8 = sub_0207aaa8(p6, (rec->he + (g->h2 - 2)) * 8, (rec->h10 + g->h4) * 8, g->hc, 0);
        } else {
            g->w8 = sub_0207a944(p6, (rec->he + (g->h2 - 2)) * 8, (rec->h10 + g->h4) * 8, g->hc, 0);
        }
    }
    g->he = p9;
    g->w18 = p8;
    sub_02051724(g->b0, g->h2, g->h4, 0xb, 2, g->w18, g->h12 + 1 + 0x10000, 2, g->h14 | 0x80);
    if (p9 == -1) {
        return;
    }
    sub_02051724(g->b0, g->h2 + 0xf, g->h4, n, 2, (s32)buf, g->h12 + 0x17 + 0x10000, 2, g->h14 | 0x80);
}
