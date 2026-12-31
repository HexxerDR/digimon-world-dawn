#include "types.h"
#include "ov03_hb.h"

extern u8 data_0223FC98[];
extern s32 sub_0224aecc(s32);
extern void sub_02234750(void);
extern void sub_0222fc30(s32);
extern void sub_02233b00(void *);

void func_ov03_0223FCCC(void)
{
    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (sub_0224aecc(0) != 0) {
        return;
    }
    sub_02234750();
    sub_0222fc30(1);
    sub_02233b00(data_0223FC98);
}
