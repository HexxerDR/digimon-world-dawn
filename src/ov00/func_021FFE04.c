#include "types.h"
#include "ov00_t.h"

s32 func_ov00_021FFE04(u8 **pp, u16 n, s16 *t)
{
    u16 k;
    u32 sum = 0;
    s32 tv;
    u8 *base;
    u16 i = 0;
    while (1) {
        if (i == n) {
            break;
        }
        if (*(u16 *)(*pp + 0xa) == 0xFFFF && *(u16 *)(*pp + 0xc) == 0xFFFF) {
            i = i + 1;
        }
        *pp = *pp + 0xe;
    }
    tv = *t;
    base = *pp;
    k = 0;
    do {
        sum = (u16)(sum + *(u16 *)(base + k * 0xe + 0xc));
        if (tv < (s32)sum) {
            *pp = *pp + k * 0xe;
            return *(s16 *)(*pp + 0xa);
        }
        k = k + 1;
    } while (!(*(s16 *)(base + k * 0xe) == -1 && *(s16 *)(base + k * 0xe + 2) == -1 &&
               *(u16 *)(base + k * 0xe + 0xa) == 0xFFFF && *(u16 *)(base + k * 0xe + 0xc) == 0xFFFF));
    *t = 0;
    return *(s16 *)(*pp + 0xa);
}
