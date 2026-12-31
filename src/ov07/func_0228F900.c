#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x12];
    s16 a;
    s16 b;
    u8 pad1[0x28 - 0x16];
} Sub0228F900;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[0x28 - 6];
    Sub0228F900 e[5];
    u8 pad[0xf0 - 0xf0];
} Ent0228F900;

typedef struct {
    u8 pad[0x1c];
    u8 *tbl;
} In0228F900;

typedef struct {
    s32 w0;
    In0228F900 *in;
} G0228F900;

extern G0228F900 g_022A4784;

#define CLR(k) do { \
    if (p->e[k].a != 0 && p->e[k].b != 0) { \
        func_02051BC4(&p->e[k]); \
        func_0201A154(&p->e[k], 0, 0x28); \
    } \
} while (0)

void func_ov07_0228F900(s16 idx)
{
    Ent0228F900 *p;
    if (g_022A4784.in == 0) return;
    p = (Ent0228F900 *)(g_022A4784.in->tbl + 0x6a4) + idx;
    if ((p->b1 & 1) == 0) return;
    func_0204FE74(p->b0, p->h2, p->h4, 9, 0xa, 0);
    func_0204FF40(p->b0);
    CLR(0);
    CLR(1);
    CLR(2);
    CLR(3);
    CLR(4);
    func_0201A154(p, 0, 0xf0);
}
