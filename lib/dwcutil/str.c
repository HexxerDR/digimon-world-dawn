/* str.c (ov03, 0x0224C8E8): string length for the Wi-Fi setup screen (str.c of Nintendo's DWC utility). Our own C. */
#include "types.h"

/* 0x0224C8E8 DWCi_STRlNLen: length of the string, at most n */
s32 DWCi_STRlNLen(const u8 *s, s32 n)
{
    s32 i;

    for (i = 0; i < n; i++) {
        if (s[i] == 0) {
            break;
        }
    }
    return i;
}
