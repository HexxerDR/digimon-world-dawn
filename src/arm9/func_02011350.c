#include "types.h"

typedef struct Lt01Obj_02011350 {
    u32 f0;
    void *f4;
} Lt01Obj_02011350;

void *sub_02010870(void);
s32 sub_02010854(void);
void sub_02005cac(void *, s32);
void sub_020074f0(void *, s32, s32);

// name in newer-version C: unknown (returns 6 when the argument is 0)
s32 func_arm9_02011350(s32 a)
{
    Lt01Obj_02011350 *o;
    s32 r;
    o = sub_02010870();
    r = sub_02010854();
    if (r != 0) {
        return r;
    }
    if (a == 0) {
        return 6;
    }
    sub_02005cac(o->f4, 0x7c0);
    sub_020074f0(o->f4, a, 0x7c0);
    return 0;
}
