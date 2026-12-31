#include "types.h"

/* Thumb. Writes six signed bytes of src as two-digit hex groups separated by ':' into dst, NUL-terminated.
   func_0222B558 writes one byte as hex at its first argument and returns the number of characters written. */
extern s32 func_0222B558(u8 *dst, s8 v);

s32 func_ov03_0222B51C(u8 *dst, s8 *src) {
    u8 *start = dst;
    u8 *q = dst;
    s32 i = 0;
    do {
        u8 *p;
        s32 n = func_0222B558(q, *src++);
        p = q + n;
        q = p;
        if (i < 5) {
            q = p + 1;
            *p = ':';
        }
        i++;
    } while (i < 6);
    *q = 0;
    return q - start;
}


