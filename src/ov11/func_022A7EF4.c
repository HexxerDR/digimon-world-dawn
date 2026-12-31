#include "types.h"
#include "ov11_y.h"

void sub_02051bc4(s32);
void sub_0201a154(s32, s32, s32);

void func_ov11_022A7EF4(u8 *obj)
{
    u8 *base = *(u8 **)(obj + 0x28);

    if (*(s16 *)(base + 0x21a6) != 0 && *(s16 *)(base + 0x21a8) != 0) {
        sub_02051bc4((s32)(base + 0x2194));
        sub_0201a154((s32)(*(u8 **)(obj + 0x28) + 0x2194), 0, 0x28);
    }
}
