#include "types.h"
#include "ov11_y.h"

void func_021FD8BC(s32, s32, s32);
void func_021FD994(s32, s32, s32, s32);
s16 *sub_0207c338(s32);
s32 sub_020306dc(s32);
void func_021FCD24(u16, s16, s16, s32, s32, s32, s32, s32, s32, u16, s32, s32);
s16 *func_021FD930(s32, s32);
s32 func_021FED14(s32, s32);
void func_021FD8F4(s32, s32, s32);
void func_021FEC18(s32, s32, s32);

void func_ov11_022A8F50(u8 *obj)
{
    s16 *r4;
    s16 *q;

    if (*(s32 *)(obj + 0x20) < 0) {
        func_021FD8BC(0, 0x10, 0x40);
        return;
    }
    r4 = sub_0207c338(*(s32 *)(obj + 0x74));
    if (obj[0x9e] == 1 && r4 != 0) {
        obj[0x9e] = 0;
        func_021FCD24(sub_020306dc(*(s32 *)(obj + 0x20)), r4[1], r4[3], 0, 0, 0, 0, 0, 5,
                      *(u16 *)(obj + 0x18), 0, 0x40);
    }
    if (r4 != 0) {
        q = func_021FD930(0, 0x40);
        r4[1] = *(s16 *)(obj + 0x9a);
        r4[3] = *(s16 *)(obj + 0x9c);
        if (q != 0) {
            q[1] = *(s16 *)(obj + 0x9a);
            q[3] = *(s16 *)(obj + 0x9c) - 0x60;
            if (func_021FED14(0, 0x40) != 0) {
                func_021FD994(0, 0, -1, 0x40);
            }
        }
    }
    if (*(s32 *)(obj + 0x20) >= 0) {
        func_021FD8F4(0, 0x10, 0x40);
    } else {
        func_021FD8BC(0, 0x10, 0x40);
    }
    if (q != 0) {
        func_021FEC18(0, 0, 0x40);
    }
}
