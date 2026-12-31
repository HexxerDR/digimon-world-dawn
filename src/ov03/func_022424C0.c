#include "types.h"
#include "ov03_hb.h"

extern u8 data_022423E0[];
extern void sub_022440b4(void);
extern void sub_02233a88(s32, s32 *);
extern void sub_0224243c(void);
extern void sub_0222f9dc(s32, s32, s32);
extern void sub_0222fff0(void);
extern void sub_02244680(void);
extern void sub_02233b00(void *);

void func_ov03_022424C0(void)
{
    s32 local;
    sub_022440b4();
    sub_02233a88(0, &local);
    sub_0224243c();
    sub_0222f9dc(0x31, -1, 0);
    if (local != 2) {
        sub_0222fff0();
    }
    if (local == 1) {
        sub_02244680();
    }
    sub_02233b00(data_022423E0);
}
