#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x2c]; s32 f2c; } S0208245C;
extern S0208245C *sub_0208245c(void);
extern void sub_0205335c(void *);
extern void sub_0207ad14(s32);

void func_ov06_022960E8(void)
{
    S0208245C *p = sub_0208245c();
    sub_0205335c((u8 *)p + 0x30);
    if (p->f2c < 0) {
        return;
    }
    sub_0207ad14(p->f2c);
    p->f2c = -1;
}
