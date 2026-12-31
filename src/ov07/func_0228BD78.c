#include "types.h"
#include "ov07_u.h"

s32 func_0202CBC4(void);
void func_0202CB34(void);

void func_ov07_0228BD78(u8 *p)
{
    switch (func_0202CBC4()) {
    case 0:
        func_0202CB34();
        *(s16 *)(p + 0x44) = 0x47e;
        break;
    case 1:
        func_0202CB34();
        *(s16 *)(p + 0x44) = 0x23be;
        break;
    }
}
