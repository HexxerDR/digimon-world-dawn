#include "types.h"
#include "arm9_d.h"

extern u8 *sub_0205f190(s32, s32);
extern u32 sub_02053ec8(s32);
extern u8 *sub_02056a94(u32);
extern u32 sub_02053f40(s32);
extern u32 sub_02053fb8(s32);

s32 func_arm9_02056994(s32 a, s32 b, s32 c)
{
    s32 sum = 0;
    u32 id = 0xffff;
    u8 *t;

    if (a == 0) {
        t = sub_0205f190(b, 0);
        if (t != 0) id = *(u16 *)(t + 4);
    } else {
        id = sub_02053ec8(b);
    }
    if (id != 0xffff) {
        sum += *(s16 *)(sub_02056a94(id) + c * 2 + 0x2e);
    }

    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 1);
        if (t != 0) id = *(u16 *)(t + 4);
    } else {
        id = sub_02053f40(b);
    }
    if (id != 0xffff) {
        sum += *(s16 *)(sub_02056a94(id) + c * 2 + 0x2e);
    }

    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 2);
        if (t != 0) id = *(u16 *)(t + 4);
    } else {
        id = sub_02053fb8(b);
    }
    if (id != 0xffff) {
        sum += *(s16 *)(sub_02056a94(id) + c * 2 + 0x2e);
    }
    return sum;
}
