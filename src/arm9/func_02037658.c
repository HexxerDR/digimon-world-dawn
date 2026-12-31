#include "types.h"

typedef struct {
    u8 pad0[0xe];
    s16 h0e;
    s16 h10;
    u8 pad1[0x1c];
    u8 b2e;
    u8 b2f;
    u8 b30;
} Unit;

typedef struct {
    s8 pad0;
    s8 flag;
    s16 w2;
    s16 w4;
    s16 w6;
} Ent;

extern Ent g_arm9_0213AA20[] __attribute__((aligned(4)));
extern u8 g_arm9_02101110[];

void sub_0204fe74(u8, s16, s16, long, long, long);
Unit *sub_0204fbdc(u8);
void sub_0207edac(s16 *, s16 *, long, long);
void sub_0207c3c8(long, long, long);
void sub_0207c078(long, long, long);
void sub_02061d5c(long);
long sub_02060a74(u16, s16, s16, u16);
typedef struct {
    u8 pad0[0x84];
    u16 h84;
    u16 h86;
} Spr;

Spr *sub_02062370(long);
long sub_02030698(long);
long sub_02030850(long);
void sub_0203d86c(unsigned long, unsigned long, u8 *, long);
void sub_02051724(u8, long, long, long, long, void *, long, long, long);
void *func_arm9_0203D714(void *, long);

void func_arm9_02037658(long a, u8 b, u8 *c, s8 *d, long *e)
{
    long i;
    long k;
    Unit *u;
    Ent *ent;
    Spr *spr;
    s16 v2[2];
    s16 v1[2];
    u8 buf[32];

    sub_0204fe74(c[0], -1, -1, -1, -1, 0xFFFF);
    sub_0204fe74(c[1], -1, -1, -1, -1, 0xFFFF);
    sub_0204fe74(c[2], -1, -1, -1, -1, 0xFFFF);
    u = sub_0204fbdc(b);
    sub_0207edac(v2, v1, 0, 0);
    if (a < 1) {
        sub_0207c3c8(u->b2e, 0x78, 0x3ff);
    } else {
        sub_0207c3c8(u->b2e, 0x78, 0x18);
    }
    if (a > 6) {
        sub_0207c3c8(u->b2f, 0x78, 0x477);
    } else {
        sub_0207c3c8(u->b2f, 0x78, 0x90);
    }

    for (i = 0; i < 3; i++) {
        for (k = 0; k < 3; k++) {
            if (e[i * 3 + k] != -1) {
                sub_02061d5c(e[i * 3 + k]);
                e[i * 3 + k] = -1;
            }
        }
    }

    for (i = 0; i < 3; i++) {
        u = sub_0204fbdc(c[i]);
        ent = &g_arm9_0213AA20[d[a + i]];
        sub_0207c3c8(u->b2e, u->h0e * 8 + 8, u->h10 * 8);
        sub_0207c078(u->b2e, a + i + 1, -1);
        if (ent->flag != 0) {
            e[i * 3] = sub_02060a74(d[a + i] + 0x256, v2[1] + (u->h0e * 8 + 0x30), v1[1] + (u->h10 * 8 + 0x20), i * 3 + 0x10);
            spr = sub_02062370(e[i * 3]);
            spr->h86 = 0x41;
            spr->h84 = 1;

            e[i * 3 + 1] = sub_02060a74(sub_02030698(ent->w2), v2[1] + (u->h0e * 8 + 0xb8), v1[1] + (u->h10 * 8 + 0x24), i * 3 + 0x11);
            spr = sub_02062370(e[i * 3 + 1]);
            spr->h86 = 0x41;
            spr->h84 = 1;
            sub_0207c3c8(u->b2f, u->h0e * 8 + 0xa0, u->h10 * 8 + 0x24);
            sub_0207c078(u->b2f, sub_02030850(ent->w2), -1);

            e[i * 3 + 2] = sub_02060a74(sub_02030698(ent->w4), v2[1] + (u->h0e * 8 + 0xe8), v1[1] + (u->h10 * 8 + 0x24), i * 3 + 0x12);
            spr = sub_02062370(e[i * 3 + 2]);
            spr->h86 = 0x41;
            spr->h84 = 1;
            sub_0207c3c8(u->b30, u->h0e * 8 + 0xd0, u->h10 * 8 + 0x24);
            sub_0207c078(u->b30, sub_02030850(ent->w4), -1);

            sub_0203d86c(ent->w6, 4, buf, 0);
            sub_02051724(c[i], 8, 1, 8, 2, buf, 0, 6, 2);
        } else {
            e[i * 3] = sub_02060a74(0x257, 0x3e7, 0x3e7, i * 3 + 0x10);
            e[i * 3 + 1] = sub_02060a74(0x73, 0x3e7, 0x3e7, i * 3 + 0x11);
            e[i * 3 + 2] = sub_02060a74(0x93, 0x3e7, 0x3e7, i * 3 + 0x12);
            sub_02051724(c[i], 8, 1, 8, 2, func_arm9_0203D714(g_arm9_02101110, 7), 0, 6, 0);
            sub_0207c3c8(u->b2f, 0x3e7, 0x3e7);
            sub_0207c3c8(u->b30, 0x3e7, 0x3e7);
        }
    }
}