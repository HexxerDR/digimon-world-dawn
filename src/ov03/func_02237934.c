#include "types.h"
#include "ov03_hb.h"

extern u8 data_02253AB0;
extern u8 data_02253AB4;
extern u8 data_0223784C[];
extern s32 sub_0224aecc(s32);
extern void sub_0223447c(void);
extern void sub_022344f8(void);
extern void sub_02233b00(void *);

void func_ov03_02237934(void)
{
    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (sub_0224aecc(0) != 0) {
        return;
    }
    if (data_02253AB0 == 0 && data_02253AB4 == 1) {
        sub_0223447c();
    } else {
        sub_022344f8();
    }
    sub_02233b00(data_0223784C);
}
