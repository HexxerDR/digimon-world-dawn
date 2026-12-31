#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x24]; s32 f24; s32 f28; u8 pad2c[5]; u8 f31; u8 pad32[2]; void *f34; } O02286834;
typedef struct { u8 pad0[0xe]; s16 w; s16 h; u8 pad12[0x1d]; u8 b2f, b30, b31, b32, b33, b34, b35, b36; } R02286834;
typedef struct { u8 pad0[0x40]; s32 f40; s16 pad44; s16 f46; s16 f48; s16 f4a; s16 f4c; s16 f4e; u8 pad50[2]; s16 f52; u8 pad54[0x22]; s16 f76; } E02286834;
extern s32 g_02134bdc;
extern u8 g_02135a50[];
extern O02286834 *sub_02082478(s32);
extern R02286834 *sub_0204fbdc(u8);
extern s32 sub_020537c8(s32);
extern E02286834 *sub_020cdc34(void *, s32);
extern void sub_0206a030(s32, E02286834 *);
extern void sub_0204fe74(u8, s32, s32, s32, s32, s32);
extern void sub_02050304(u8, s32, s32, s32);
extern void sub_0207c37c(u8, s32, s32);

void func_ov06_02286834(s32 idx)
{
    O02286834 *o = sub_02082478(g_02134bdc);
    R02286834 *rc = sub_0204fbdc(o->f31);
    E02286834 *a;
    E02286834 *b;
    if (sub_020537c8(7) == 0 || idx == o->f28) {
        return;
    }
    o->f28 = idx;
    o->f24 = idx;
    b = sub_020cdc34(o->f34, idx);
    a = sub_020cdc34(g_02135a50, o->f24);
    sub_0206a030(0, b);
    sub_0206a030(1, a);
    if (b == 0 || a == 0) {
        sub_0204fe74(o->f31, -1, -1, -1, -1, 0xFFFF);
        sub_02050304(o->f31, 1, 999, 999);
        sub_02050304(o->f31, 2, 999, 999);
        sub_02050304(o->f31, 3, 999, 999);
        sub_02050304(o->f31, 4, 999, 999);
        sub_02050304(o->f31, 5, 999, 999);
        sub_02050304(o->f31, 6, 999, 999);
        sub_02050304(o->f31, 7, 999, 999);
        sub_02050304(o->f31, 8, 999, 999);
        return;
    }
    if (a->f48 > b->f48) {
        sub_0207c37c(rc->b2f, (rc->w + 10) * 8, (rc->h + 6) * 8 - 2);
    } else {
        sub_0207c37c(rc->b2f, 999, 999);
    }
    if (a->f4a > b->f4a) {
        sub_0207c37c(rc->b30, (rc->w + 10) * 8, (rc->h + 8) * 8 - 2);
    } else {
        sub_0207c37c(rc->b30, 999, 999);
    }
    if (a->f4c > b->f4c) {
        sub_0207c37c(rc->b31, (rc->w + 10) * 8, (rc->h + 10) * 8 - 2);
    } else {
        sub_0207c37c(rc->b31, 999, 999);
    }
    if (a->f4e > b->f4e) {
        sub_0207c37c(rc->b32, (rc->w + 10) * 8, (rc->h + 12) * 8 - 2);
    } else {
        sub_0207c37c(rc->b32, 999, 999);
    }
    if (a->f52 > b->f52) {
        sub_0207c37c(rc->b33, (rc->w + 10) * 8, (rc->h + 14) * 8 - 2);
    } else {
        sub_0207c37c(rc->b33, 999, 999);
    }
    if (a->f40 > b->f40) {
        sub_0207c37c(rc->b34, rc->w * 8 + 0x34, rc->h * 8 + 0x20);
    } else {
        sub_0207c37c(rc->b34, 999, 999);
    }
    if (a->f46 > b->f46) {
        sub_0207c37c(rc->b35, rc->w * 8 + 0x6C, rc->h * 8 + 0x20);
    } else {
        sub_0207c37c(rc->b35, 999, 999);
    }
    if (a->f76 > b->f76) {
        sub_0207c37c(rc->b36, rc->w * 8 + 0x73, rc->h * 8 + 0x12);
    } else {
        sub_0207c37c(rc->b36, 999, 999);
    }
}
