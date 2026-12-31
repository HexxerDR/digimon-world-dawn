#include "types.h"
#include "ov03_h.h"
extern u8 data_ov003_02253a78[];

s32 sub_0222b330(void);
void sub_02006fdc(void);
void func_0224BAD4(void *);

void func_ov03_02234724(void)
{
    if (sub_0222b330() != 1) {
        sub_02006fdc();
    }
    func_0224BAD4((void *)data_ov003_02253a78);
}
