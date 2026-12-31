#include "types.h"
#include "ov06_v.h"

extern void *sub_0208245c(void);
extern void sub_0228dd6c(void *);
extern void sub_0228e3d4(void *);
extern void sub_0228dbb0(void *);
extern void *g_02298ae8;

void func_ov06_0228D24C(void)
{
    void *p = sub_0208245c();
    sub_0228dd6c(p);
    sub_0228e3d4(p);
    sub_0228dbb0(p);
    g_02298ae8 = 0;
}
