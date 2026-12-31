#include "types.h"

s32 __aeabi_idivmod(s32 a, s32 b);

s32 func_ov03_0222D74C(u8 *out, s8 *str, s32 len)
{
    s32 i;
    s32 acc;
    s32 saved;
    s32 c;

    acc = 0;
    saved = acc;
    {
        for (i = 0; i < len; i++) {
            c = str[i];
            switch (c) {
            case '0': case '1': case '2': case '3': case '4':
            case '5': case '6': case '7': case '8': case '9':
                acc += c - 0x30;
                break;
            case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
                acc += c - 0x57;
                break;
            case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
                acc += c - 0x37;
                break;
            default:
                return 0;
            }
            if (i % 2 == 0) {
                acc <<= 4;
            } else {
                out[i / 2] = acc;
                acc = saved;
            }
        }
    }
    return 1;
}
