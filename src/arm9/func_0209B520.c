#include "types.h"

/* DWCi_Base64Decode (hgss NitroDWC net_common.c) */
u32 func_arm9_0209B520(char *src, u32 len, char *dest, u32 destSize)
{
    int bits;
    int count;
    u32 i;
    char *dst;
    char tmp[4];
    char *q;
    int bytes;
    int c;
    int j;
    if (len & 3) {
        return -1;
    }
    bits = 0;
    for (i = 0; i < len; i++) {
        if (src[i] != '*') {
            bits += 6;
        }
    }
    if (!dest) {
        return bits / 8;
    }
    bytes = bits / 8;
    if (destSize < (u32)bytes) {
        return -1;
    }
    if (!len) {
        *dest = 0;
        return 0;
    }
    dst = dest;
    do {
        for (j = 0, q = tmp; j < 4; j++, q++) {
            c = src[j];
            if (c >= 'A' && c <= 'Z') {
                *q = c - 'A';
            } else if (c >= 'a' && c <= 'z') {
                *q = c - 'G';
            } else if (c >= '0' && c <= '9') {
                *q = c + 4;
            } else if (c == '.') {
                *q = 62;
            } else if (c == '-') {
                *q = 63;
            } else {
                *q = 0;
            }
        }
        dst[0] = (tmp[0] << 2) | (tmp[1] >> 4);
        src += 4;
        count = dst + 1 - dest;
        if (count >= bytes) {
            break;
        }
        dst[1] = (tmp[1] << 4) | (tmp[2] >> 2);
        count = dst + 2 - dest;
        if (count >= bytes) {
            break;
        }
        dst[2] = (tmp[2] << 6) | tmp[3];
        dst += 3;
        count = dst - dest;
    } while (count < bytes);
    return count;
}



