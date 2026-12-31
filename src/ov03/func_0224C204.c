#include "types.h"
#include "ov03_h.h"

extern u8 data_02253BB4[];
void sub_0200cb40(void);
void sub_0200c778(s32);
s32 sub_0200c764(s32);
void func_0224BAD4(void *);

void func_ov03_0224C204(void)
{
    s32 n = 4;
    do {
        sub_0200cb40();
        sub_0200c778(n);
    } while (sub_0200c764(n) != 0);
    func_0224BAD4(data_02253BB4);
}
