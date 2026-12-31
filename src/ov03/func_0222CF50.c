#include "types.h"

/* AES key wrap (RFC 3394): out = IV block followed by the wrapped key blocks. */

typedef unsigned long long u64t;

#define SWAP64(x)                                 \
    ((((x) & 0x00000000000000ffULL) << 56) |      \
     (((x) & 0x000000000000ff00ULL) << 40) |      \
     (((x) & 0x0000000000ff0000ULL) << 24) |      \
     (((x) & 0x00000000ff000000ULL) << 8) |       \
     (((x) & 0x000000ff00000000ULL) >> 8) |       \
     (((x) & 0x0000ff0000000000ULL) >> 24) |      \
     (((x) & 0x00ff000000000000ULL) >> 40) |      \
     (((x) & 0xff00000000000000ULL) >> 56))

typedef struct Block0222CF50 {
    u8 b[8];
} Block0222CF50;

s32 func_0222CA28(u32 *rk, const u8 *key, s32 keyBits);
void sub_0201a0e8(void *dst, const void *src, u32 size);
void func_0222CD10(const u8 *a, const u8 *b, u8 *dst);
void func_0222C444(const u32 *rk, s32 rounds, const u8 *in, u8 *out);

s32 func_ov03_0222CF50(u8 *out, const u8 *in, u32 len, const u8 *key, u32 keyLen)
{
    u64t t;
    u32 iv[2];
    u8 a[8];
    Block0222CF50 r;
    u32 rk[81];
    u64t count;
    s32 i;
    s32 j;
    s32 n;
    s32 rounds;

    iv[0] = 0xa6a6a6a6;
    iv[1] = 0xa6a6a6a6;

    if ((len & 7) != 0 || (keyLen & 7) != 0) {
        return 0;
    }
    n = len >> 3;
    if (n < 2) {
        return 0;
    }

    rounds = func_0222CA28(rk, key, keyLen << 3);
    sub_0201a0e8(out + 8, in, len);
    __memcpy(a, iv, 8);
    for (j = 0; j < 6; j++) {
        for (i = 1; i <= n; i++) {
            __memcpy(&r, out + i * sizeof(r), sizeof(r));
            func_0222C444(rk, rounds, a, a);
            count = (u64t)n * j + i;
            t = SWAP64(count);
            func_0222CD10(a, (u8 *)&t, a);
            __memcpy(out + i * sizeof(r), &r, sizeof(r));
        }
    }
    __memcpy(out, a, 8);
    return 1;
}