#include "types.h"
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    s32 w14;
    u8 pad18[0x88];
    u8 ba0;
} O02062B1C;
void func_arm9_02062B1C(O02062B1C *o)
{
    if (o->w10 == 0 && o->w14 == 0) return;
    o->ba0 = 0;
    if (o->w14 > 0) {
        o->ba0 |= 4;
    } else if (o->w14 < 0) {
        o->ba0 |= 1;
    }
    if (o->w10 > 0) {
        o->ba0 |= 8;
    } else if (o->w10 < 0) {
        o->ba0 |= 2;
    }
}
