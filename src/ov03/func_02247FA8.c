#include "types.h"
#include "ov03_h.h"

void sub_02248dd8(s32);
void sub_02006fdc(void);

void func_ov03_02247FA8(u8 *p)
{
    if (*(u16 *)(p + 2) == 8) {
        sub_02248dd8(9);
        sub_02006fdc();
    }
}
