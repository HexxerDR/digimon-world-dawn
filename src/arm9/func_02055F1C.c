#include "types.h"
#include "arm9_ca.h"

extern u8 *sub_0205f190(s32, s32);
extern u32 sub_02053ec8(s32);
extern u8 *sub_02056a94(u32);
extern u32 sub_02053f40(s32);
extern u32 sub_02053fb8(s32);

s32 func_arm9_02055F1C(s32 param_1, s32 param_2)
{
    s32 sum = 0;
    u32 id = 0xffff;
    u8 *t;

    if (param_1 == 0) {
        t = sub_0205f190(param_2, 0);
        if (t != 0) id = *(u16 *)(t + 4);
    } else {
        id = sub_02053ec8(param_2);
    }
    if (id != 0xffff) {
        sum += *(s16 *)(sub_02056a94(id) + 0x18);
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 1);
        if (t != 0) id = *(u16 *)(t + 4);
    } else {
        id = sub_02053f40(param_2);
    }
    if (id != 0xffff) {
        sum += *(s16 *)(sub_02056a94(id) + 0x18);
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 2);
        if (t != 0) id = *(u16 *)(t + 4);
    } else {
        id = sub_02053fb8(param_2);
    }
    if (id != 0xffff) {
        sum += *(s16 *)(sub_02056a94(id) + 0x18);
    }

    return sum;
}
