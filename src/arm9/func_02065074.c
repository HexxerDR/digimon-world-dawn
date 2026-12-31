#include "types.h"
#include "arm9_j.h"

extern void sub_02063a24(s32 *);
extern void sub_02063ee8(s32 *);

void func_arm9_02065074(s32 *p)
{
    if (p[0x10c / 4] == 1) {
        sub_02063a24(p);
    }
    if (p[0x10c / 4] != 2) {
        return;
    }
    sub_02063ee8(p);
}
