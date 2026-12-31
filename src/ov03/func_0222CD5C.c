#include "types.h"

/* AES key unwrap (RFC 3394): returns 0 when the recovered IV block is wrong. */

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

typedef struct Block0222CD5C {
    u8 b[8];
} Block0222CD5C;

s32 func_0222C864(u32 *rk, const u8 *key, s32 keyBits);
void sub_0201a0e8(void *dst, const void *src, u32 size);
s32 sub_0201a1c0(const void *a, const void *b, u32 size);
void func_0222CD10(const u8 *a, const u8 *b, u8 *dst);
void func_0222C01C(const u32 *rk, s32 rounds, const u8 *in, u8 *out);

s32 func_ov03_0222CD5C(Block0222CD5C *out, Block0222CD5C *in, u32 len, const u8 *key, u32 keyLen)
{
    u64t t;
    u32 iv[2];
    u8 a[8];
    Block0222CD5C r;
    u32 rk[81];
    u64t count;
    s32 i;
    s32 j;
    s32 n;
    s32 rounds;
    s32 ok;

    ok = 1;
    iv[0] = 0xa6a6a6a6;
    iv[1] = 0xa6a6a6a6;

    if ((len & 7) != 0 || (keyLen & 7) != 0) {
        return 0;
    }
    n = (len - 1) >> 3;
    if (n < 2) {
        return 0;
    }

    rounds = func_0222C864(rk, key, keyLen << 3);
    __memcpy(a, in, 8);
    sub_0201a0e8(out, in + 1, len - 1);
    for (j = 5; j >= 0; j--) {
        for (i = n; i > 0; i--) {
            count = (u64t)n * j + i;
            t = SWAP64(count);
            func_0222CD10(a, (u8 *)&t, a);
            r = out[i - 1];
            func_0222C01C(rk, rounds, a, a);
            out[i - 1] = r;
        }
    }
    if (sub_0201a1c0(iv, a, 8) != 0) {
        ok = 0;
    }
    return ok;
}