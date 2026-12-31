#include "types.h"
#include "ov06_v.h"

typedef struct { s32 f0; u8 pad4[0x6e]; s16 f72; } S022937F8;
extern void sub_0202e5d4(s32, s32);
extern void sub_0202e5f0(s32, s32);

void func_ov06_022937F8(S022937F8 *p)
{
    p->f72 = p->f72 + 1;
    if (p->f72 >= 5) {
        p->f72 = 5;
    }
    sub_0202e5d4(p->f0, 0x800);
    sub_0202e5f0(p->f0, 0xc000);
}
