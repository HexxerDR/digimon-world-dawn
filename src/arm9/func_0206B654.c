#include "types.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u16 ha;
    s32 w[4];
    u16 h1c;
    u8 pad1e[2];
    s32 w20;
    u16 h24;
    u8 pad26[2];
    s32 w28;
    u16 h2c;
    s16 h2e;
    s16 h30;
    u16 h32;
    u16 h34;
    u16 h36;
    u8 p38[0x28];
    u8 p60[0x28];
    u8 p88[0x28];
    u8 pb0[0x28];
} G06B654;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u16 ha;
    u16 hc;
    u16 he;
    u16 h10;
    s16 h12;
    s16 h14;
    u16 h16;
    u16 h18;
} S06B654;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} B06B654;

extern G06B654 g_arm9_0217EE10[];
extern const s16 g_arm9_02125190[];
extern u16 g_arm9_02125178[];
extern B06B654 *sub_0204fbdc(u8);
extern u8 *func_arm9_02032E4C(u16);
extern void sub_0201a154(u8 *, s32, s32);
extern s32 sub_0207aaa8(u16, s32, s32, u16, u16);
extern s32 sub_0207a944(u16, s32, s32, u16, u16);
extern void sub_0207c078(s32, s16, s32);
extern void sub_0207c034(s32, s16, s32);
extern s32 sub_0203334c(u8, s16, s16, u16, u16);
extern s32 sub_020332d4(u8, s16, s16, u16, u16);

void func_arm9_0206B654(s16 idx, S06B654 *src)
{
    G06B654 *g;
    s32 i;
    B06B654 *b;
    u8 *ent;

    g = &g_arm9_0217EE10[idx];
    if ((g->b1 & 1) != 0) {
        return;
    }
    g->b0 = src->b0;
    g->b1 = 3;
    g->h2 = src->h2;
    g->h4 = src->h4;
    g->h6 = src->h6;
    g->h8 = src->h8;
    g->ha = src->ha;
    ent = func_arm9_02032E4C(g->ha);
    g->h1c = src->hc;
    g->h2c = src->h10;
    g->h24 = src->he;
    g->h2e = src->h12;
    g->h30 = src->h14;
    g->h32 = src->h16;
    g->h34 = src->h18;
    g->h36 = 0xc0;
    sub_0201a154(g->p38, 0, 0x28);
    sub_0201a154(g->p60, 0, 0x28);
    sub_0201a154(g->p88, 0, 0x28);
    sub_0201a154(g->pb0, 0, 0x28);

    if (g->b0 != 0xff) {
        b = sub_0204fbdc(g->b0);
        if ((g->h34 & 1) != 0) {
            for (i = 0; i < 4; i++) {
                g->w[i] = sub_0207aaa8(g_arm9_02125178[i],
                    (b->he + (g->h2 + g_arm9_02125190[i * 2])) * 8,
                    (b->h10 + (g->h4 + g_arm9_02125190[i * 2 + 1])) * 8 + 0x10,
                    g->h1c, 0);
                sub_0207c078(g->w[i], 0, -1);
            }
            if (ent != 0) {
                g->w28 = sub_0203334c(ent[4], (b->he + (g->h2 + 13)) * 8,
                    (b->h10 + (g->h4 + 4)) * 8, g->h2c, 0xffff);
            }
            g->w20 = sub_0207aaa8(0x1f2, (b->he + (g->h2 + 4)) * 8 + 3,
                (b->h10 + g->h4) * 8, g->h24, 0);
        } else {
            for (i = 0; i < 4; i++) {
                g->w[i] = sub_0207a944(g_arm9_02125178[i],
                    (b->he + (g->h2 + g_arm9_02125190[i * 2])) * 8,
                    (b->h10 + (g->h4 + g_arm9_02125190[i * 2 + 1])) * 8 + 0x10,
                    g->h1c, 0);
                sub_0207c034(g->w[i], 0, -1);
            }
            if (ent != 0) {
                g->w28 = sub_020332d4(ent[4], (b->he + (g->h2 + 13)) * 8,
                    (b->h10 + (g->h4 + 4)) * 8, g->h2c, 0xffff);
            }
            g->w20 = sub_0207a944(0x1f2, (b->he + (g->h2 + 4)) * 8 + 3,
                (b->h10 + g->h4) * 8, g->h24, 0);
        }
    } else {
        if ((g->h34 & 1) != 0) {
            for (i = 0; i < 4; i++) {
                g->w[i] = sub_0207aaa8(g_arm9_02125178[i],
                    (g->h2 + g_arm9_02125190[i * 2]) * 8,
                    (g->h4 + g_arm9_02125190[i * 2 + 1]) * 8 + 0x10,
                    g->h1c, 0);
                sub_0207c078(g->w[i], 0, -1);
            }
            if (ent != 0) {
                g->w28 = sub_0203334c(ent[4], (g->h2 + 13) * 8,
                    (g->h4 + 4) * 8, g->h2c, 0xffff);
            }
            g->w20 = sub_0207aaa8(0x1f2, (g->h2 + 4) * 8 + 3, g->h4 * 8, g->h24, 0);
        } else {
            for (i = 0; i < 4; i++) {
                g->w[i] = sub_0207a944(g_arm9_02125178[i],
                    (g->h2 + g_arm9_02125190[i * 2]) * 8,
                    (g->h4 + g_arm9_02125190[i * 2 + 1]) * 8 + 0x10,
                    g->h1c, 0);
                sub_0207c034(g->w[i], 0, -1);
            }
            if (ent != 0) {
                g->w28 = sub_020332d4(ent[4], (g->h2 + 13) * 8,
                    (g->h4 + 4) * 8, g->h2c, 0xffff);
            }
            g->w20 = sub_0207a944(0x1f2, (g->h2 + 4) * 8 + 3, g->h4 * 8, g->h24, 0);
        }
    }
}
