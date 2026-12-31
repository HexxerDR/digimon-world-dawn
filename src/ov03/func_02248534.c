#include "types.h"
#include "ov03_h.h"

void sub_02248db8(void);
void sub_02248dd8(s32);

void func_ov03_02248534(u8 *p)
{
    if (*(u16 *)(p + 2) != 0) {
        sub_02248db8();
    } else {
        sub_02248dd8(1);
    }
}
