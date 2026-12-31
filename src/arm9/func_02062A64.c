#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    s32 w10;
    s32 w14;
    u8 pad18[0xc];
    u32 flags;
    u8 pad28[0x7a - 0x28 - 0];
    s16 h7a;
    u8 pad7c[0xa0 - 0x7c];
    u8 ba0;
} O_02062A64;

void func_arm9_02062A64(O_02062A64 *o, u32 kk)
{
    u32 k;
    if ((o->flags & 1) == 0) {
        return;
    }
    k = kk & 0xff;
    o->ba0 = kk;
    if (k & 4) {
        if (k & 8) {
            o->h7a = 11;
        } else if (k & 2) {
            o->h7a = 14;
        } else {
            o->h7a = 15;
        }
    } else if (k & 1) {
        if (k & 8) {
            o->h7a = 9;
        } else if (k & 2) {
            o->h7a = 12;
        } else {
            o->h7a = 8;
        }
    } else {
        if (k & 8) {
            o->h7a = 10;
        } else if (k & 2) {
            o->h7a = 13;
        }
    }
    if (o->w10 != 0 && o->w14 != 0) {
        return;
    }
    if (o->h7a >= 8) {
        o->h7a = o->h7a - 8;
    }
}

