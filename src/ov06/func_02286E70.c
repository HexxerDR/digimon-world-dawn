#include "types.h"
#include "ov06_s.h"

extern s32 g_02298a58;
extern void *sub_0208245c(void);
extern void sub_0204b62c(s32, s16, s16);
extern void sub_0204f208(s32);
extern void sub_0202de40(void);

void func_ov06_02286E70(void)
{
    s32 i;
    sub_0208245c();
    for (i = 0; i < 4; i++) {
        sub_0204b62c(i, 0, 0);
    }
    sub_0204f208(2);
    sub_0204f208(1);
    sub_0202de40();
    g_02298a58 = 0;
}
