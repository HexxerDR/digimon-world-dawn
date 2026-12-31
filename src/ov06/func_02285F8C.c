#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x24]; s16 f24; u8 pad26[0xe]; u16 f34; } S02285F8C;
extern void sub_02061ca8(s32);
extern void sub_020823d8(void *);

void func_ov06_02285F8C(S02285F8C *p)
{
    if (p->f24 == 0 && p->f34 != 0xffff) {
        sub_02061ca8(p->f34);
    }
    sub_020823d8(p);
}
