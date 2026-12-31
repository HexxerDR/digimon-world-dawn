#include "types.h"

extern void *data_02253A34;
extern u8 data_02003024[];
extern u8 data_02250650[];
extern s32 data_02250600[];
extern u8 data_02003364[];

void *sub_0224bb48(s32, s32);
void sub_0222fcb8(s32, s32);
s32 sub_02233a60(void);

void func_ov03_02230080(void)
{
    s32 r;

    data_02253A34 = sub_0224bb48(0xc0, 4);
    sub_0222fcb8((s32)data_02250650, (s32)data_02003024);
    r = sub_02233a60();
    switch (r) {
    case 0:
        sub_0222fcb8(data_02250600[0], (s32)data_02003364);
        break;
    case 1:
        sub_0222fcb8(data_02250600[1], (s32)data_02003364);
        break;
    }
}
