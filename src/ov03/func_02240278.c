#include "types.h"
#include "ov03_hb.h"

extern s32 sub_0224aecc(s32);
extern void sub_0222fc30(s32);
extern void sub_02233b00(void *);
extern u8 g_ov03_02240244[];

void func_ov03_02240278(void)
{
    if (sub_0224aecc(1) != 0) return;
    if (sub_0224aecc(0) != 0) return;
    sub_0222fc30(1);
    sub_02233b00(g_ov03_02240244);
}
