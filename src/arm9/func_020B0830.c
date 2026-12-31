#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b0420(s32, s32, s32, s32, s32, s32 *);
s32 sub_02028d40(s32, s32);
void sub_020b08ac(void *, s32, s32);
extern u8 g_arm9_0212B31C[];
extern u8 g_arm9_0212B2F0[];

typedef struct {
    s32 f00;
    u8 pad04[4];
    s32 f08;
    u8 pad0c[8];
    s32 f14;
} CalcS;

/* a NULL key reports an error; the function then runs on with key = 0 as in the ROM */
void func_arm9_020B0830(CalcS *p, s32 a, s32 key)
{
    s32 tmp;
    s32 r;

    if (key == 0) {
        sub_02019ad4(g_arm9_0212B31C, g_arm9_0212B2F0, 0, 0xb7);
    }
    r = sub_020b0420(a, p->f14, p->f00, p->f08, key, &tmp);
    r = sub_02028d40(r - p->f14, p->f08);
    sub_020b08ac(p, a, r);
}
