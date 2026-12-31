#include "types.h"

/* DWCi_Base64Encode (NitroDWC net_common.c; hgss template) */
extern char *g_arm9_02129C08;

void func_02007528(void *p, u8 v, u32 n);
void func_020075BC(const void *src, void *dst, u32 len);

int func_arm9_0209B6B0(const u8 *src, u32 len, char *dest, u32 destSize)
{
    int rem;
    int count;
    const u8 *next;
    const u8 *end;
    char *nextOut;
    char *out;

    struct {
        u8 first, second, third;
    } in;

    u32 outLen;

    outLen = (len / 3) * 4 + (len % 3 ? 4 : 0);
    if (!dest) {
        return outLen;
    }
    if (destSize < outLen) {
        return -1;
    }
    next = src;
    end = src + len;
    nextOut = dest;
    while (next != end) {
        int bits;
        rem = end - next;
        bits = rem * 8;
        count = bits / 6 + (bits % 6 != 0);
        if (rem >= 3) {
            rem = 3;
        }
        func_02007528((void *)&in, 0, 3);
        out = nextOut;
        func_020075BC(next, (void *)&in, rem);
        nextOut[0] = g_arm9_02129C08[in.first >> 2];
        if (count < 2) {
            nextOut[1] = '*';
        } else {
            int a = in.first, b = in.second;
            nextOut[1] = g_arm9_02129C08[((a << 4) & 63) | (b >> 4)];
        }
        if (count < 3) {
            nextOut[2] = '*';
        } else {
            int a = in.second, b = in.third;
            nextOut[2] = g_arm9_02129C08[((a << 2) & 63) | (b >> 6)];
        }
        if (count < 4) {
            nextOut[3] = '*';
        } else {
            int a = in.third;
            nextOut[3] = g_arm9_02129C08[a & 63];
        }
        next += rem;
        nextOut += 4;
    }
    return nextOut - dest;
}