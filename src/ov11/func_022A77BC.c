#include "types.h"
#include "ov11_y.h"

void sub_0207ac54(s32);
void sub_0207765c(s32);

void func_ov11_022A77BC(u8 *obj)
{
    sub_0207ac54(*(s32 *)(obj + 0x60));
    sub_0207765c(*(s32 *)(obj + 0x38));
    *(s32 *)(obj + 0x38) = -1;
}
