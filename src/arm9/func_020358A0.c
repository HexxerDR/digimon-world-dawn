#include "types.h"

s32 func_arm9_020358A0(u8 *p)
{
    s32 s = 0;
    s32 v;

    v = *(s32 *)(p + 0x40);
    if (v >= 0x4b0) {
        s += 3;
    } else if (v >= 0x12c) {
        s += 2;
    } else {
        s += 1;
    }
    v = *(s16 *)(p + 0x46);
    if (v >= 0x4b0) {
        s += 3;
    } else if (v >= 0x12c) {
        s += 2;
    } else {
        s += 1;
    }
    v = *(s16 *)(p + 0x48);
    if (v >= 0x12c) {
        s += 3;
    } else if (v >= 0x5a) {
        s += 2;
    } else {
        s += 1;
    }
    v = *(s16 *)(p + 0x4a);
    if (v >= 0x12c) {
        s += 3;
    } else if (v >= 0x5a) {
        s += 2;
    } else {
        s += 1;
    }
    v = *(s16 *)(p + 0x4c);
    if (v >= 0x12c) {
        s += 3;
    } else if (v >= 0x5a) {
        s += 2;
    } else {
        s += 1;
    }
    v = *(s16 *)(p + 0x4e);
    if (v >= 0x12c) {
        s += 3;
    } else if (v >= 0x5a) {
        s += 2;
    } else {
        s += 1;
    }
    v = *(s16 *)(p + 0x70);
    if (v >= 0x5a) {
        s += 3;
    } else if (v >= 0x3c) {
        s += 2;
    } else {
        s += 1;
    }
    return s;
}
