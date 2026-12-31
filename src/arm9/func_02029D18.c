#include "types.h"
#include "arm9_lib9.h"

extern void sub_02029d50(void);
extern s32 sub_02003c48(void);
extern s32 data_02134984[];

s32 func_arm9_02029D18(void)
{
    s32 r;
    sub_02029d50();
    r = sub_02003c48();
    if (r == -3) {
        data_02134984[4] = 0;
        return 0;
    }
    data_02134984[4] = r;
    return 1;
}
