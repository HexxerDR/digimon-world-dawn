#include "types.h"

extern s32 sub_0224aecc(s32);
extern void sub_0224cbe4(s32, s32);
extern void sub_0224aa64(s32);
extern void sub_0223006c(void);
extern void sub_0222ff48(void);
extern void sub_022340cc(s32);
extern void sub_0223415c(void);
extern void sub_02244cbc(void);
extern void sub_02233a2c(void);
extern s32 data_02253A7C;

void func_ov03_022347BC(void)
{

    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (sub_0224aecc(0) != 0) {
        return;
    }
    sub_0224cbe4(0, 0);
    sub_0224cbe4(1, 0);
    sub_0224aa64(1);
    sub_0224aa64(0);
    sub_0223006c();
    sub_0222ff48();
    sub_022340cc(data_02253A7C);
    sub_0223415c();
    sub_02244cbc();
    sub_02233a2c();
}
