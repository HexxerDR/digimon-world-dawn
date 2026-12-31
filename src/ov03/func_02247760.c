#include "types.h"

extern u8 *data_02253B68;
extern s32 sub_02014810(s32, s32);
extern s32 sub_02006b84(void);
extern void sub_02006b98(s32);
extern void sub_02016408(s32);

void func_ov03_02247760(s32 a)
{
    u32 m5;
    u8 *p;
    s32 e;

    if (sub_02014810(a, 1) != 0) {
        return;
    }
    m5 = (u16)~(1 << a);
    e = sub_02006b84();
    p = data_02253B68;
    *(u16 *)(p + 2) = (u16)(*(u16 *)(p + 2) & m5);
    p = data_02253B68;
    *(u16 *)(p + 4) = (u16)(*(u16 *)(p + 4) & m5);
    p = data_02253B68;
    *(u16 *)(p + 6) = (u16)(*(u16 *)(p + 6) & m5);
    p = data_02253B68;
    *(u16 *)(p + 8) = (u16)(*(u16 *)(p + 8) & m5);
    p = data_02253B68;
    *(u16 *)(p + 0xa) = (u16)(*(u16 *)(p + 0xa) & m5);
    p = data_02253B68;
    *(u16 *)(p + 0xc) = (u16)(*(u16 *)(p + 0xc) & m5);
    sub_02006b98(e);
    sub_02016408(a);
}
