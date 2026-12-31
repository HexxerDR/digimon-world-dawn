#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_0203E4F4(void);
extern void sub_020e6dcc(void);
extern s32 sub_020e6e14(void);

void func_arm9_02046604(u8 *o)
{
    u8 *s = func_arm9_0203E4F4();
    switch (*(s32 *)(s + 0x2c)) {
    case 0:
        sub_020e6dcc();
        *(s32 *)(o + 0x18) -= 2;
        *(s32 *)(s + 0x2c) += 1;
        func_arm9_0203EC50(o);
        break;
    case 1:
        if (sub_020e6e14() == 1) {
            *(s32 *)(s + 0x2c) = 0x1f4;
        } else {
            *(s32 *)(o + 0x18) -= 2;
        }
        func_arm9_0203EC50(o);
        break;
    case 0x1f4:
        break;
    }
}
