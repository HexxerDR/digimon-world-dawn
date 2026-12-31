#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x38]; s8 f38; u8 f39; } S0228F104;
extern void sub_0204f99c(s32);
extern void sub_0204f4a4(s32);

void func_ov06_0228F104(S0228F104 *p)
{
    if (p->f39 != 0xff) {
        sub_0204f99c(p->f39);
        p->f39 = 0xff;
    }
    if (p->f38 < 0) {
        return;
    }
    sub_0204f4a4(p->f38);
    p->f38 = -1;
}
