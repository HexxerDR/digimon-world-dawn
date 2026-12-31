#include "types.h"

// CPSi_char_from_big (NitroWiFi CPS bignum)
void func_arm9_02092A78(u8 *dst, u16 *src, int nbytes, int n)
{
    dst += nbytes - 1;
    while (nbytes > 1) {
        *dst-- = (u8)*src;
        *dst-- = (u8)(*src++ >> 8);
        nbytes -= 2;
    }
    if (nbytes > 0) {
        *dst = (u8)*src;
    }
}
