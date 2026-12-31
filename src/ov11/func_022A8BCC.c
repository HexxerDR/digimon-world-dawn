#include "types.h"
#include "ov11_y.h"

void sub_0201a154(s32, s32, s32);
u8 *sub_022a90a4(s32);
s32 sub_020330f0(s32);
s32 sub_020331d4(s32);

void func_ov11_022A8BCC(u16 *out)
{
    s32 i;
    s32 k;
    s32 a;
    s32 b;

    sub_0201a154((s32)out, -1, 0x614);
    k = 0;
    i = 0;
    do {
        if (sub_022a90a4(i)[0x3b] != 0) {
            a = sub_020330f0(i);
            b = sub_020331d4(i);
            if (a != 0 || b != 0) {
                out[k] = (u16)i;
            } else {
                out[k] = 0xfffe;
            }
            k++;
        }
        i++;
    } while (i < 0x30a);
}
