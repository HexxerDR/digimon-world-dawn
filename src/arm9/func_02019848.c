#include "types.h"

void sub_02019820(s8 *);

// name in newer-version C: unknown (bounded string copy, terminates the destination, then calls a helper on the source)
void func_arm9_02019848(s8 *dst, s8 *src, s32 n)
{
    s32 i = 0;
    s32 lim = n - 1;
    if (lim > 0) {
        do {
            dst[i] = *src;
            if (*src == 0) {
                break;
            }
            i++;
            src++;
        } while (i < lim);
    }
    if (i >= n - 1) {
        if (n != 0) {
            dst[i] = 0;
        }
    }
    sub_02019820(src);
}
