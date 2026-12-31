#include "types.h"

u32 func_0208A6DC(void *data, u32 len, u32 sum);

// Template: check_tcpudpsum (pokebw2 cps.c:467)
BOOL func_arm9_0208A63C(void *data, u32 len, u8 *ip, u32 proto)
{
    u32 sum = func_0208A6DC(ip + 0xc, 8, func_0208A6DC(data, len, proto));

    sum += len;

    if (sum & 0x10000) {
        sum = (sum + 1) & 0xffff;
    }
    return sum != 0xffff;
}
