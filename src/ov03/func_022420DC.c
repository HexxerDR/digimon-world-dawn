#include "types.h"
#include "ov03_hb.h"

extern u8 data_02242020[];
extern void sub_02233a88(s32, s32 *);
extern void sub_0224544c(void);
extern void sub_0224adec(s32, s32, s32, s32);
extern void sub_02233b00(void *);

void func_ov03_022420DC(void)
{
    s32 local;
    sub_02233a88(0, &local);
    if (local != 0) {
        sub_0224544c();
    }
    sub_0224adec(3, 1, 1, 8);
    sub_0224adec(3, 0, 0x15, 8);
    sub_02233b00(data_02242020);
}
