#include "types.h"
#include "arm9_aa.h"

typedef struct {
    s32 a[80];
    s32 b[80];
    u16 c[80];
    u16 n0;
    u16 n1;
    u16 n2;
} Tbl63F04;

typedef struct {
    u16 h0;
    u16 h2;
    u16 h4;
    u16 h6;
    u16 h8;
    u16 ha;
} Res63F04;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wc;
    s32 w10;
    s32 w14;
    u8 pad18[0xc];
    u32 w24;
    u8 pad28[2];
    u16 h2a;
    u16 h2c;
    u8 pad2e[0x46];
    u16 h74;
    u8 pad76[2];
    u8 b78[2];
    s16 h7a;
    u8 pad7c[0x18];
    s32 w94;
    Res63F04 *w98;
    u8 pad9c[0x58];
    Tbl63F04 *wf4;
} Obj63F04;

extern u8 g_021710DC[];
extern Res63F04 *sub_02062440(s32, u16, u8 *);

void func_arm9_02063F04(Obj63F04 *p)
{
    s32 k;

    p->wf4 = (Tbl63F04 *)g_021710DC;
    if (func_arm9_0202EAFC(0xc2d) == 0) {
        u32 v = p->w24 & 0xf0;
        if (v == 0x20) {
            k = p->wf4->n0 - 1;
        } else if (v == 0x30) {
            k = p->wf4->n1 - 1;
        } else if (v == 0x40) {
            k = p->wf4->n2 - 1;
        }
        p->w10 = p->wf4->a[k] - p->w0;
        p->w14 = p->wf4->b[k] - p->w4;
        p->h7a = p->wf4->c[k];
        if ((p->w24 & 0x4000) == 0) {
            if (p->w0 == p->w8 && p->w4 == p->wc) {
                p->h7a = p->h7a - 8;
            }
            if (p->h7a < 0) {
                p->h7a = p->h7a + 8;
            }
        }
    }
    if ((p->w24 & 0x8000) == 0) {
        p->w98 = sub_02062440(p->w94, p->h7a, p->b78);
        p->h74 = p->w98->ha;
    }
    p->h2a = p->w98->h4 >> 1;
    p->h2c = p->w98->h6 >> 1;
}
