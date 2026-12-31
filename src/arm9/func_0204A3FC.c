#include "types.h"
#include "arm9_ca.h"

void func_arm9_0204A3FC(s32 a, s32 *p)
{
    s32 *q = sub_0205adf0(a);
    p[0] = sub_02081f64(p + 3, q[0]);
    p[1] = sub_02081ebc(p + 4, q[1]);
    p[2] = sub_0208200c(p + 5, q[2]);
}
