#include "types.h"
#include "arm9_d.h"

typedef struct { s16 x; s16 y; } XY02038F5C;

typedef struct {
    u8 pad0[0x27];
    s8 b27;
    u8 b28;
    u8 pad29[0x27];
    s16 h50;
} O02038F5C;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
    u8 pad12[0x1c];
    u8 b2e;
    u8 b2f;
    u8 pad30;
    u8 b31;
    u8 b32;
    u8 b33;
} V02038F5C;

extern u32 sub_02080abc(void);
extern O02038F5C *func_arm9_02082478(s32);
extern V02038F5C *sub_0204fbdc(u8);
extern void sub_0207edac(s16 *, s16 *, s32, s32);
extern void sub_02038444(s8);
extern s32 sub_0202bf7c(u8);
extern void sub_0207c3c8(s32, s32, s32);
extern u8 *func_arm9_02062370(s32);
extern u8 g_0213D900[];
extern XY02038F5C g_arm9_02101058[];
extern s16 g_arm9_0210105A[];

void func_arm9_02038F5C(s32 unused, s32 idx)
{
    s16 v1[2];
    s16 v2[2];
    u32 keys;
    O02038F5C *o;
    s32 i;
    V02038F5C *v;
    u8 *e;
    s32 k;

    keys = sub_02080abc();
    o = func_arm9_02082478(*(s32 *)(g_0213D900 + 0x10));
    v = sub_0204fbdc(o->b28);
    sub_0207edac(v1, v2, 0, 0);
    if (o->h50 >= 0) {
        if (o->h50 != idx) {
            sub_02038444(idx + o->b27 * 16);
            o->h50 = idx;
        } else if ((keys & 0x200) != 0 || sub_0202bf7c(v->b2e) != 0) {
            o->h50 = -1;
        } else if ((keys & 0x100) != 0 || sub_0202bf7c(v->b2f) != 0) {
            o->h50 = -2;
        } else if ((keys & 0x400) != 0 || sub_0202bf7c(v->b31) != 0) {
            o->h50 = -3;
        } else if ((keys & 2) != 0 || sub_0202bf7c(v->b32) != 0) {
            o->h50 = -4;
        }
        sub_02038444(idx + o->b27 * 16);
        sub_0207c3c8(v->b33, v->he * 8 + g_arm9_02101058[idx].x + 0x10, v->h10 * 8 + g_arm9_02101058[idx].y + 0x10);
    } else {
        sub_0207c3c8(v->b33, 0x3e7, 0x3e7);
    }
    for (i = 0; i < 16; i++) {
        if (((s16 *)((u8 *)o + 0x30))[i] != -1) {
            e = func_arm9_02062370(((s16 *)((u8 *)o + 0x30))[i]);
            *(s16 *)(e + 2) = v1[1] + v->he * 8 + g_arm9_02101058[i].x + 0x10;
            *(s16 *)(e + 6) = v2[1] + v->h10 * 8 + g_arm9_02101058[i].y + 0x20;
        }
    }
}
