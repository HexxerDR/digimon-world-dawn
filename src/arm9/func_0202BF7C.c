#include "types.h"
#include "arm9_ca.h"
#include "nitro_hwreg.h"

extern s32 sub_0208117c(void);
extern s32 sub_0208118c(void);
extern s32 sub_0208119c(void);
extern void sub_0202c064(s32, s32, s32);
extern void sub_0202c044(s32, s32, s32);

s32 func_arm9_0202BF7C(s32 a)
{
    s32 f = (reg_GX_POWCNT & 0x8000) >> 15;
    s16 x;
    s16 y;
    if (sub_0208117c() == 0) {
        return 0;
    }
    x = sub_0208118c();
    y = sub_0208119c();
    if (f == 1) {
        sub_0202c064(a, x, y);
        return;
    }
    sub_0202c044(a, x, y);
}
