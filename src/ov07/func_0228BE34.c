#include "types.h"
#include "ov07_u.h"

s32 func_0202CBC4(void);
void func_0202CB34(void);

void func_ov07_0228BE34(u8 *p)
{
    switch (func_0202CBC4()) {
    case 0:
        func_0202CB34();
        *(s16 *)(p + 0x44) = 0x4b0;
        break;
    case 1:
        func_0202CB34();
        *(s16 *)(p + 0x44) = 0x23f0;
        break;
    }
}
