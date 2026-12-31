/* util_base64 of the DWC library (NitroDWC, auth): Base64 as the authentication server uses it ('.' and '-' for 62 and 63, '*' to
 * fill up).
 * Our own C; names from the public header auth/util_base64.h (ntrtwl). */
#include <nitro.h>
#include <auth/util_base64.h>

static char * base64_table = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789.-";

int DWC_Auth_Base64Encode (const char * src, const unsigned long srclen, char * dst, const unsigned long dstlen)
{
    int rem;
    int count;
    const char * next;
    const char * end;
    char * nextOut;
    char * out;
    struct {
        u8 first, second, third;
    } in;
    u32 outLen;

    outLen = (srclen / 3) * 4 + (srclen % 3 ? 4 : 0);
    if (!dst) {
        return outLen;
    }
    if (dstlen < outLen) {
        return -1;
    }

    next = src;
    end = src + srclen;
    nextOut = dst;
    while (next != end) {
        int bits;

        rem = end - next;
        bits = rem * 8;
        count = bits / 6 + (bits % 6 != 0);
        if (rem >= 3) {
            rem = 3;
        }
        MI_CpuClear8(&in, 3);
        out = nextOut;
        MI_CpuCopy8(next, &in, rem);
        nextOut[0] = base64_table[in.first >> 2];
        if (count < 2) {
            nextOut[1] = '*';
        } else {
            int a = in.first, b = in.second;
            nextOut[1] = base64_table[((a << 4) & 63) | (b >> 4)];
        }
        if (count < 3) {
            nextOut[2] = '*';
        } else {
            int a = in.second, b = in.third;
            nextOut[2] = base64_table[((a << 2) & 63) | (b >> 6)];
        }
        if (count < 4) {
            nextOut[3] = '*';
        } else {
            int a = in.third;
            nextOut[3] = base64_table[a & 63];
        }
        next += rem;
        nextOut += 4;
    }
    return nextOut - dst;
}

int DWC_Auth_Base64Decode (const char * src, const unsigned long srclen, char * dst, const unsigned long dstlen)
{
    int bits;
    int count;
    u32 i;
    char * out;
    char tmp[4];
    char * q;
    int bytes;
    int c;
    int j;

    if (srclen & 3) {
        return -1;
    }

    bits = 0;
    for (i = 0; i < srclen; i++) {
        if (src[i] != '*') {
            bits += 6;
        }
    }
    if (!dst) {
        return bits / 8;
    }
    bytes = bits / 8;
    if (dstlen < (u32)bytes) {
        return -1;
    }
    if (!srclen) {
        *dst = 0;
        return 0;
    }

    out = dst;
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
        out[0] = (tmp[0] << 2) | (tmp[1] >> 4);
        src += 4;
        count = out + 1 - dst;
        if (count >= bytes) {
            break;
        }
        out[1] = (tmp[1] << 4) | (tmp[2] >> 2);
        count = out + 2 - dst;
        if (count >= bytes) {
            break;
        }
        out[2] = (tmp[2] << 6) | tmp[3];
        out += 3;
        count = out - dst;
    } while (count < bytes);
    return count;
}
