#include "types.h"
#include "ov12_n.h"

extern void sub_0202B404(s32);
extern void sub_0207AD14(s32);

void func_ov12_022A7478(u8 *p) {
    s32 i;
    if (*(s32 *)(p + 0x70) != -1) {
        sub_0202B404(*(s32 *)(p + 0x70));
        *(s32 *)(p + 0x70) = -1;
    }
    for (i = 0; i < 3; i++) {
        sub_0207AD14(((s32 *)(*(u8 **)(p + 0x1c) + 0x118))[i]);
    }
}
