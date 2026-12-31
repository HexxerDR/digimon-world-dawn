#include "types.h"
#include "ov11_y.h"

s32 sub_02032ba4(s32);
void sub_020075bc(s32, s32, s32);

void func_ov11_022A90C8(u8 *obj)
{
    s32 i;
    s32 j;

    i = 0;
    j = 0;
    do {
        sub_020075bc(sub_02032ba4(i), *(s32 *)(obj + 0x28) + 0x2320 + j, 0x44);
        i++;
        j += 0x44;
    } while (i < 0x30a);
}
