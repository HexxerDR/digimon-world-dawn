#include "types.h"
extern void DWCi_MOV_WH_StateOutStartParent(void);

extern s32 sub_020119d8(void *);
extern void sub_02248db8(void);
extern u8 *data_02253B88;

s32 func_ov03_02248BB8(void)
{
    s32 v;

    v = *(s32 *)(data_02253B88 + 0x40) - 4;
    if ((u32)v <= 2) {
        return 1;
    }
    if (sub_020119d8((void *)DWCi_MOV_WH_StateOutStartParent) != 2) {
        sub_02248db8();
        return 0;
    }
    *(u16 *)(data_02253B88 + 0x50) = 0;
    *(u16 *)(data_02253B88 + 0x52) = 1;
    return 1;
}
