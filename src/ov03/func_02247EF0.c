#include "types.h"
#include "ov03_hb.h"

extern u8 data_02247FA8[];
extern void sub_02248db8(void);
extern void sub_02248dd8(s32);
extern s32 sub_02011498(void *);

void func_ov03_02247EF0(u16 *p)
{
    if (p[1] != 0) {
        sub_02248db8();
        sub_02248dd8(10);
        return;
    }
    if (sub_02011498(data_02247FA8) != 0) {
        sub_02248db8();
        sub_02248dd8(10);
        return;
    }
    sub_02248dd8(1);
}
