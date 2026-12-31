#include "types.h"
#include "ov06_v.h"

extern void sub_0228a2b0(void);
extern void sub_020823e8(void *);
extern void *g_02298ae0;

s32 func_ov06_0228A3A0(s32 a)
{
    sub_0228a2b0();
    if (a == 1) {
        sub_020823e8(g_02298ae0);
    }
    return 1;
}
