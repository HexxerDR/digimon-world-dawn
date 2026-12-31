#include "types.h"

extern u8 data_02251568[];
extern u8 data_0225156A[];

typedef struct ArcState {
    u32 a0;
    u32 a4;
    u8 *tbl;
    u32 n;
} ArcState;

s32 func_022282D0(void *a, u32 c);
u8 *func_0222A3F8(u32 c);
s32 func_02227E34(u8 *t);
void sub_0222a3e4(u8 *t);
void func_02228010(void *a, void *b, s32 n);
void func_02228374(void *s, u8 *key, u32 keylen, u32 n);
void func_02228344(void *ctx, u8 *dst, u8 *src, u32 n);

s32 func_ov03_02228474(void *a, void *b, u32 c, u8 *d, void *e, void *f, u32 g)
{
    ArcState st;
    u16 buf;

    *d = (u8)func_022282D0(a, c);
    st.tbl = func_0222A3F8(c);
    if (st.tbl == 0) {
        return -1;
    }
    buf = (u16)func_02227E34(st.tbl);
    func_02228010(e, &buf, 2);
    func_02228010(data_02251568, e, 2);
    func_02228010(data_0225156A, f, g);
    func_02228374(&st, data_02251568, g + 2, c);
    func_02228344(&st, b, a, c);
    sub_0222a3e4(st.tbl);
    return 0;
}
