#include "types.h"
#include "ov03_hb.h"

extern u8 data_02237CB8[];
extern u8 data_02253AB8;
extern u8 data_02238010[];
extern void sub_02234518(void *);
extern void sub_0223804c(void);
extern void sub_0222fbb4(s32);
extern void sub_0222f1d8(s32);
extern void sub_02244d90(s32);
extern void sub_02233b00(void *);

void func_ov03_022380E8(void)
{
    sub_02234518(data_02237CB8);
    data_02253AB8 = 0;
    sub_0223804c();
    sub_0222fbb4(0x1c);
    sub_0222f1d8(0);
    sub_02244d90(0xb);
    sub_02233b00(data_02238010);
}
