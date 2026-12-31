#include "types.h"
#include "ov03_hb.h"

extern s32 sub_022469e0(void);
extern void sub_02244d90(s32);
extern void sub_022469f4(void);
extern void sub_022432c4(s32);
extern void sub_02233b00(void *);
extern u8 *data_02253AF4;
extern u8 g_ov03_0223C348[];

void func_ov03_0223C374(void)
{
    if (sub_022469e0() != 0) return;
    sub_02244d90(6);
    sub_022469f4();
    sub_022432c4(*(s32 *)(data_02253AF4 + 0xc));
    sub_02233b00(g_ov03_0223C348);
}
