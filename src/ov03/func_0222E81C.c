#include "types.h"

void func_02005B98(u8 *a);
void func_02005B28(u8 *a);
extern u8 data_0225256C[];
extern void (*data_022524BC)(void *p);

/* template: none (Thumb, push {r4, lr} ... pop {r4}; pop {r3}; bx r3) */
void func_ov03_0222E81C(s32 unused, void *p, s32 n)
{
    if (p != 0 && n > 0) {
        func_02005B98(data_0225256C);
        data_022524BC(p);
        func_02005B28(data_0225256C);
    }
}
