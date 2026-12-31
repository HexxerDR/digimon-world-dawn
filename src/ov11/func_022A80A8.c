#include "types.h"
#include "ov11_y.h"

void sub_0202b404(s32);
void sub_0207ac54(s32);

void func_ov11_022A80A8(u8 *obj)
{
    if (*(s32 *)(obj + 0x50) != -1) {
        sub_0202b404(*(s32 *)(obj + 0x50));
        *(s32 *)(obj + 0x50) = -1;
    }
    sub_0207ac54(*(s32 *)(obj + 0x64));
    sub_0207ac54(*(s32 *)(obj + 0x68));
}
