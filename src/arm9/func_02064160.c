#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[4];
    u16 h4;
    u16 h6;
    u8 pad8[2];
    u16 ha;
} R_02064160;

typedef struct {
    u8 pad0[0x24];
    u32 flags;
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
    R_02064160 *w98;
} O_02064160;

extern R_02064160 *sub_02062440(s32, u16, u8 *);

void func_arm9_02064160(O_02064160 *o)
{
    if ((o->flags & 0x8000) == 0) {
        o->w98 = sub_02062440(o->w94, o->h7a, o->b78);
        o->h74 = o->w98->ha;
    }
    o->h2a = o->w98->h4 >> 1;
    o->h2c = o->w98->h6 >> 1;
}
