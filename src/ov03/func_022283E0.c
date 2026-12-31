#include "types.h"

extern u8 data_02251568[];
extern u8 data_0225156A[];

typedef struct ArcState {
    u32 a0;
    u32 a4;
    u8 *tbl;
    u32 n;
} ArcState;

u8 *func_0222A3F8(u32 c);
void func_02229738(s32 v);
void func_02228010(void *a, const void *b, s32 n);
void func_02228374(void *s, u8 *key, u32 keylen, u32 n);
void func_02228344(void *ctx, u8 *dst, const u8 *src, u32 n);
u8 func_022282D0(const u8 *a, u32 c);
void sub_0222a3e4(u8 *t);

s32 func_ov03_022283E0(const u8 *in, u8 *out, u32 length, u8 checksum, const u8 *iv, const u8 *key, u32 keyLength)
{
    ArcState st;
    u8 actual;

    st.tbl = func_0222A3F8(length);
    if (st.tbl == 0) {
        func_02229738(2);
        return -1;
    }
    func_02228010(data_02251568, iv, 2);
    func_02228010(data_0225156A, key, keyLength);
    func_02228374(&st, data_02251568, keyLength + 2, length);
    func_02228344(&st, out, in, length);
    actual = func_022282D0(out, length);
    if (actual != checksum) {
        func_02229738(0x12);
        sub_0222a3e4(st.tbl);
        return -1;
    }
    sub_0222a3e4(st.tbl);
    return 0;
}
