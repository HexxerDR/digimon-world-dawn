#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_0203E4F4(void);
extern void sub_020e6e50(void);
extern s32 sub_020e6e68(void);

void func_arm9_02046680(u8 *p)
{
    u8 *q = func_arm9_0203E4F4();
    s32 v = *(s32 *)(q + 0x2c);
    if (v == 0)
        return;
    switch (v) {
    case 0x1f4:
        sub_020e6e50();
        *(s32 *)(p + 0x18) -= 2;
        *(s32 *)(q + 0x2c) += 1;
        func_arm9_0203EC50(p);
        break;
    case 0x1f5:
        if (sub_020e6e68() == 1) {
            *(s32 *)(q + 0x2c) = 0;
        } else {
            *(s32 *)(p + 0x18) -= 2;
        }
        func_arm9_0203EC50(p);
        break;
    }
}
