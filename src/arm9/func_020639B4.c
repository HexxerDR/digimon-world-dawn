#include "types.h"
typedef struct {
    u8 pad0[4];
    u16 h4;
    u16 h6;
    u8 pad8[2];
    u16 ha;
} R020639B4;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    s32 w14;
    u8 pad18[0xc];
    u32 w24;
    u8 pad28[2];
    s16 h2a;
    s16 h2c;
    u8 pad2e[0x46];
    s16 h74;
    u8 pad76[2];
    u8 b78[2];
    u16 h7a;
    u8 pad7c[0x18];
    s32 w94;
    R020639B4 *w98;
} O020639B4;
extern void sub_02062bb4(O020639B4 *);
extern R020639B4 *sub_02062440(s32, u16, u8 *);
void func_arm9_020639B4(O020639B4 *o)
{
    o->w10 = 0;
    o->w14 = 0;
    if ((o->w24 & 0x4000) == 0) sub_02062bb4(o);
    if ((o->w24 & 0x8000) == 0) {
        o->w98 = sub_02062440(o->w94, o->h7a, o->b78);
        o->h74 = o->w98->ha;
    }
    o->h2a = o->w98->h4 >> 1;
    o->h2c = o->w98->h6 >> 1;
}
