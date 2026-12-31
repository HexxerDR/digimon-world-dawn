#include "types.h"
#include "ov11_y.h"

extern s32 g_0218EA0C;

void sub_020807cc(void);
void sub_020c6d28(s32, s32);
void sub_0205fc44(s32);

void func_ov11_022A7A64(u8 *obj)
{
    s32 v = *(s32 *)(*(u8 **)(obj + 0x28) + 0x78);

    if (v != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, v);
    *(s32 *)(*(u8 **)(obj + 0x28) + 0x78) = 0;
    sub_0205fc44(*(s32 *)(obj + 0x48));
    *(s32 *)(obj + 0x48) = -1;
    sub_0205fc44(*(s32 *)(obj + 0x4c));
    *(s32 *)(obj + 0x4c) = -1;
}
