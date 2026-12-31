#include "types.h"

// Ones' complement sum over a byte range, following the ntrtwl calc_checksum_do shape (ROM listing is the reference)
u32 func_arm9_0208A6DC(u8 *s, u32 len, u32 sum)
{
    u32 t;

    if ((u32)s & 1) {
        while (len > 1) {
            sum += (u16)((s[0] << 8) | s[1]);
            s += 2;
            len -= 2;
        }
    } else {
        sum = (u16)(((u16)sum >> 8) | ((u16)sum << 8));
        while (len > 1) {
            sum += *(u16 *)s;
            s += 2;
            len -= 2;
        }
        t = ((sum >> 8) & 0xff00ff) | ((sum << 8) & 0xff00ff00);
        sum = (t >> 16) | (t << 16);
    }

    if (len != 0) {
        sum += s[0] << 8;
    }

    sum = (sum & 0xffff) + (sum >> 16);
    sum = (u16)(sum + (sum >> 16));
    return sum;
}
