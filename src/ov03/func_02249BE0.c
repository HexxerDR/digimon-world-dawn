#include "types.h"

extern u8 *data_02253B8C;
extern void sub_0224847c(s32);
extern s32 sub_02010cec(void);
extern void sub_020075bc(void *, void *, s32);

void func_ov03_02249BE0(void)
{
    sub_0224847c(*(s32 *)(data_02253B8C + 0xac8));
    data_02253B8C[0xa90] = 1;
    *(u16 *)(data_02253B8C + 0x600 + 0x48) = (u16)sub_02010cec();
    sub_020075bc(*(void **)(data_02253B8C + 0xaa4), data_02253B8C + 0xa50, 0x40);
    data_02253B8C[0xa93] = 0;
    *(s32 *)(data_02253B8C + 0x204) = 0;
    *(u16 *)(data_02253B8C + 0x600 + 0x48) = *(u16 *)(data_02253B8C + 0x600 + 0x48) + 1;
}
