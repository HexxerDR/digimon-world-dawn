#include "types.h"
#include "arm9_j.h"

u8 *sub_0205f190(u32 a);
s32 sub_0206ea90(u16 a);

s32 func_arm9_0206EA6C(u32 *p) {
    u8 *r = sub_0205f190(p[0]);
    if (r == NULL) {
        return 6;
    }
    return sub_0206ea90(*(u16 *)(r + 4));
}
