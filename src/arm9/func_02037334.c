#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x30];
    u8 b30;
} Rec02037334;

typedef struct {
    u8 pad0[0x20];
    s8 b20;
    u8 b21;
    u8 pad22[3];
    s8 b25;
    s8 b26;
    u8 pad27[0x60 - 0x27];
    s16 h60;
} Obj02037334;

extern u8 g_0213D900[];
extern u32 sub_02080abc(void);
extern u32 sub_02080aec(void);
extern u32 sub_02080aac(void);
extern Obj02037334 *sub_02082478(s32);
extern u8 *sub_0204fbdc(u8);
extern s32 sub_0202bf7c(u8);
extern void sub_0204bfa4(s32);
extern void sub_02037658(s32, s32, u8 *, u8 *, u8 *);
extern void sub_02037b28(s32, u8 *, s32);
extern void sub_02038444(s8);

void func_arm9_02037334(s32 arg)
{
    u32 flags;
    u32 pad;
    Obj02037334 *o;
    u8 *rec;
    s32 a;
    s32 b;

    flags = sub_02080abc();
    pad = sub_02080aec();
    sub_02080aac();
    o = sub_02082478(*(s32 *)(g_0213D900 + 8));
    rec = sub_0204fbdc(o->b21);
    a = o->b25;
    b = o->b26;
    if ((flags & 2) != 0 || sub_0202bf7c(rec[0x30]) != 0) {
        sub_0204bfa4(3);
        o->h60 = -4;
        return;
    }
    if (pad & 0x40) {
        o->b26 = o->b26 - 1;
        if (o->b26 < 0) {
            o->b26 = 0;
            o->b25 = o->b25 - 1;
            if (o->b25 < 0) {
                o->b25 = 0;
            }
        }
    } else if (pad & 0x20) {
        o->b25 = o->b25 - 2;
        if (o->b25 < 0) {
            o->b25 = 0;
        }
    } else if (pad & 0x80) {
        o->b26 = o->b26 + 1;
        if (o->b26 > 2) {
            o->b26 = 2;
            o->b25 = o->b25 + 1;
            if (o->b25 > 7) {
                o->b25 = 7;
            }
        }
    } else if (pad & 0x10) {
        o->b25 = o->b25 + 2;
        if (o->b25 > 7) {
            o->b25 = 7;
        }
    } else if (sub_0202bf7c(rec[0x2e]) != 0) {
        o->b25 = o->b25 - 1;
        if (o->b25 < 0) {
            o->b25 = 0;
        }
    } else if (sub_0202bf7c(rec[0x2f]) != 0) {
        o->b25 = o->b25 + 1;
        if (o->b25 > 7) {
            o->b25 = 7;
        }
    } else if (arg != -1) {
        o->b26 = arg;
    }
    if (o->b25 != a) {
        sub_02037658(o->b25, o->b21, (u8 *)o + 0x22, (u8 *)o + 0x2c, (u8 *)o + 0x38);
    }
    if (o->b26 != b) {
        sub_02037b28(o->b26, (u8 *)o + 0x22, o->b20);
    }
    if (o->b25 == a && o->b26 == b) {
        return;
    }
    sub_0204bfa4(0);
    sub_02038444((((s8 *)o) + (o->b25 + o->b26))[0x2c]);
}
