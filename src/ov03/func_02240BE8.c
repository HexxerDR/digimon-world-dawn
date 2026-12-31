#include "types.h"

extern s32 sub_0224aecc(s32);
extern u8 *sub_02244ca8(void);
extern void sub_0222f86c(void);
extern void sub_0224adec(s32, s32, s32, s32);
extern void sub_02233b00(void *);
extern u8 *data_02253B14;
extern u8 data_02253B10;
extern u8 data_02240A28[];

void func_ov03_02240BE8(void)
{

    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (data_02253B14[0x1d] == 1) {
        if (data_02253B10 == 3 || sub_02244ca8()[0xe7] != 0xff) {
            sub_0222f86c();
        }
    }
    sub_0224adec(3, 1, 1, 8);
    sub_0224adec(3, 0, 0x14, 8);
    sub_02233b00(data_02240A28);
}
