#include "types.h"

extern s32 data_ov02_0218A870[];

typedef struct Func022516DCArg {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Func022516DCArg;

/* 0x022516DC: struct passed by value (push {r0-r3}); adds a and b into two words of the global block (+0, +8) */
void func_ov02_022516DC(Func022516DCArg v) {
    data_ov02_0218A870[0] = data_ov02_0218A870[0] + v.a;
    data_ov02_0218A870[2] = data_ov02_0218A870[2] + v.b;
}
