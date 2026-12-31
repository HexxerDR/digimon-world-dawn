#include "types.h"
#include "ov03_hb.h"

extern s32 data_02250600[];
extern void *data_02253A34;
extern u8 data_0222FF90[];
extern s32 sub_0222fd00(s32);
extern void *sub_02249f1c(s32, void *, s32);
extern void sub_020074f0(void *, void *, s32);
extern void sub_02249ee0(void *);
extern void sub_0224cd08(s32, void *, s32, s32);

void func_ov03_02230010(s32 idx)
{
    void *p = sub_02249f1c(sub_0222fd00(data_02250600[idx]), 0, 4);
    sub_020074f0(p, data_02253A34, 0xc0);
    sub_02249ee0(p);
    sub_0224cd08(1, data_0222FF90, 0, 0x78);
}
