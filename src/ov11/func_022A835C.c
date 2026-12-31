#include "types.h"
#include "ov11_y.h"

void sub_0202b404(s32);

void func_ov11_022A835C(u8 *obj)
{
    if (*(s32 *)(obj + 0x3c) == -1) {
        return;
    }
    sub_0202b404(*(s32 *)(obj + 0x3c));
    *(s32 *)(obj + 0x3c) = -1;
}
