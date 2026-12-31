#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x2c]; s32 f2c; } S02082478;
extern S02082478 *sub_02082478(void);
extern void sub_0207ad14(s32);
extern void sub_020823e8(void *);

void func_ov06_02295F84(void *a)
{
    S02082478 *p = sub_02082478();
    if (p->f2c >= 0) {
        sub_0207ad14(p->f2c);
        p->f2c = -1;
    }
    sub_020823e8(a);
}
