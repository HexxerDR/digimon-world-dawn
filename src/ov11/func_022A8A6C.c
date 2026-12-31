#include "types.h"
#include "ov11_y.h"

void sub_0202b404(s32);

void func_ov11_022A8A6C(u8 *obj)
{
    if (*(s32 *)(obj + 0x44) == -1) {
        return;
    }
    sub_0202b404(*(s32 *)(obj + 0x44));
    *(s32 *)(obj + 0x44) = -1;
}
