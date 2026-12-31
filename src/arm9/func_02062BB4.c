#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    s32 w10;
    s32 w14;
    u8 pad18[0x7a - 0x18];
    s16 h7a;
    u8 pad7c[0xa0 - 0x7c];
    u8 ba0;
} O_02062BB4;

extern void sub_02062b1c(O_02062BB4 *);

void func_arm9_02062BB4(O_02062BB4 *o)
{
    sub_02062b1c(o);
    if (o->w10 != 0 || o->w14 != 0) {
        if (o->ba0 & 4) {
            if (o->ba0 & 8) {
                o->h7a = 11;
            } else if (o->ba0 & 2) {
                o->h7a = 14;
            } else {
                o->h7a = 15;
            }
        } else if (o->ba0 & 1) {
            if (o->ba0 & 8) {
                o->h7a = 9;
            } else if (o->ba0 & 2) {
                o->h7a = 12;
            } else {
                o->h7a = 8;
            }
        } else {
            if (o->ba0 & 8) {
                o->h7a = 10;
            } else if (o->ba0 & 2) {
                o->h7a = 13;
            }
        }
        return;
    }
    if (o->h7a >= 8) {
        o->h7a = o->h7a - 8;
    }
}
