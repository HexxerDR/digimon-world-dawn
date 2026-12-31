#include "types.h"
#include "ov12_n.h"

extern s8 sub_0204E8D4(s32, s32, s8);
extern s8 sub_0204E95C(s32, s32, s8);

void func_ov12_022AB0A4(u8 *p) {
    *(s8 *)(p + 0x64) = sub_0204E8D4(0x62, -1, 7);
    *(s8 *)(p + 0x65) = sub_0204E8D4(0x5E, -1, 8);
    *(s8 *)(p + 0x66) = sub_0204E95C(0x62, -1, 6);
    *(s8 *)(p + 0x67) = sub_0204E95C(0x5E, -1, 7);
}
