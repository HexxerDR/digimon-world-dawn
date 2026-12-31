#include "types.h"

extern u8 *sub_0205f190(s32, s32);
extern u32 sub_02053ec8(s32);
extern u8 *sub_02056a94(u32);
extern u32 sub_02053f40(s32);
extern u32 sub_02053fb8(s32);

s32 func_arm9_02056798(s32 a, s32 b)
{
    s32 m;
    u32 id;
    u8 *t;
    s32 v;

    m = 0;
    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 0);
        if (t != 0) id = *(u16 *)(t + 4);
    } else {
        id = sub_02053ec8(b);
    }
    if (id != 0xffff) {
        v = *(s16 *)(sub_02056a94(id) + 0x44);
        if (v > 0) m = v;
    }
    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 1);
        if (t != 0) id = *(u16 *)(t + 4);
    } else {
        id = sub_02053f40(b);
    }
    if (id != 0xffff) {
        v = *(s16 *)(sub_02056a94(id) + 0x44);
        if (m < v) m = v;
    }
    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 2);
        if (t != 0) id = *(u16 *)(t + 4);
    } else {
        id = sub_02053fb8(b);
    }
    if (id != 0xffff) {
        v = *(s16 *)(sub_02056a94(id) + 0x44);
        if (m < v) m = v;
    }
    return m;
}

