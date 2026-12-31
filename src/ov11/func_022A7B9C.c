#include "types.h"
#include "ov11_y.h"

void sub_02030d44(s32, s32);
void sub_0206a030(s32, s32);

void func_ov11_022A7B9C(u8 *obj)
{
    if (*(s32 *)(obj + 0x20) >= 0) {
        sub_02030d44(*(s32 *)(obj + 0x20), (s32)(*(u8 **)(obj + 0x28) + 0x21bc));
        *(*(u8 **)(obj + 0x28) + 0x21d7) = 0xff;
        *(*(u8 **)(obj + 0x28) + 0x21d9) = 0xff;
    }
    sub_0206a030(0, *(s32 *)(obj + 0x20) >= 0 ? (s32)(*(u8 **)(obj + 0x28) + 0x21bc) : 0);
}
