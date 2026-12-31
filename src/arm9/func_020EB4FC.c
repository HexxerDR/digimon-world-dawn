#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    u8 pad20[0x14];
    s8 b34;
    u8 b35;
} Obj4FC;

typedef struct {
    u16 a, b, c, d;
} Q4;

typedef struct {
    u8 pad0[4];
    u8 t[4];
    u16 v[4];
    Q4 q;
} Tbl4FC;

extern Tbl4FC g_arm9_0211CD84;
extern void sub_0204ffe4(u8, s8, Q4, s32, s32);
extern void sub_020e9400(void);
extern s32 sub_0203deb4(u16);
extern void sub_020517e8(u8, u8, u8, u8, u8, s32, u16, s32, s32, s32, u16);

typedef struct {
    u16 v[4];
    u8 t[4];
} Loc4;

void func_arm9_020EB4FC(Obj4FC *o)
{
    s32 i;
    u16 acc;
    Loc4 L;

    acc = 0;
    L.t[0] = g_arm9_0211CD84.t[0];
    L.t[1] = g_arm9_0211CD84.t[1];
    L.t[2] = g_arm9_0211CD84.t[2];
    L.t[3] = g_arm9_0211CD84.t[3];
    L.v[0] = g_arm9_0211CD84.v[0];
    L.v[1] = g_arm9_0211CD84.v[1];
    L.v[2] = g_arm9_0211CD84.v[2];
    L.v[3] = g_arm9_0211CD84.v[3];
    sub_0204ffe4(o->b35, o->b34, g_arm9_0211CD84.q, 0, 0);
    if (o->w1c == 1) {
        L.v[0] = 0x15e;
    }
    sub_020e9400();
    if (func_arm9_02030C20() & 6) {
        L.v[2] = 0x162;
    }
    for (i = 0; i < 4; i++) {
        sub_020517e8(o->b35, L.t[0], L.t[1], L.t[2], L.t[3], sub_0203deb4(L.v[i]), acc, 12, 3, 2, 0);
        acc = L.t[2] * L.t[3] + acc;
        L.t[1] += L.t[3];
    }
}
