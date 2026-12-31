#include "types.h"
#include "ov09_k.h"

void sub_02061c88(void);

void func_ov09_0228EF3C(u8 *p)
{
    if (*(u16 *)(p + 0x92) == 0) {
        return;
    }
    *(u16 *)(p + 0x92) = 0;
    sub_02061c88();
}
