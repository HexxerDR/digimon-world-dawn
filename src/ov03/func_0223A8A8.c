#include "types.h"
#include "ov03_h.h"

extern u8 data_0223A7D0[];
s32 sub_0224aecc(s32);
void sub_02231d64(void);
void sub_02244d90(s32);
void sub_02233b00(void *);

void func_ov03_0223A8A8(void)
{
    if (sub_0224aecc(1) != 0) {
        return;
    }
    sub_02231d64();
    sub_02244d90(0x15);
    sub_02233b00(data_0223A7D0);
}
