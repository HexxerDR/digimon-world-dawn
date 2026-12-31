#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern void sub_02006bf4(s32);
extern void sub_0200d99c(void);

void func_ov03_022368C0(void)
{
    if (sub_0224aecc(1)) {
        return;
    }
    if (sub_0224aecc(0)) {
        return;
    }
    sub_02006bf4(0x1000000);
    sub_0200d99c();
}

