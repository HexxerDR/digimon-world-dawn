#include "types.h"
#include "ov06_v.h"

extern void sub_0208245c(void);
extern void sub_020cbdb0(void);
extern void sub_020cbdc8(void);
extern void sub_020604e8(void);
extern void sub_020d2a70(s32, s32);
extern s32 g_02298b50;

void func_ov06_02293238(void)
{
    sub_0208245c();
    sub_020cbdb0();
    sub_020cbdc8();
    sub_020604e8();
    sub_020d2a70(1, 2);
    sub_020d2a70(1, 0);
    g_02298b50 = 0;
}
