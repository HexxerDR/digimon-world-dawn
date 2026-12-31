#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u32 w[0x11];
} C20_020664AC;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
    u8 pad8[0x1e - 8];
    u16 h1e;
    u32 w20;
    u32 w24;
    u8 pad28[1];
    u8 b29;
    u8 pad2a[0x7a - 0x2a];
    s16 h7a;
    u8 pad7c[0x84 - 0x7c];
    u16 h84;
    u16 h86;
    u8 pad88[0x8c - 0x88];
    u16 h8c;
    u8 pad8e[0xec - 0x8e];
    C20_020664AC cec;
} S020664AC;

typedef struct {
    s16 h0;
    s16 h2;
    u16 h4;
    u8 pad6[2];
    u32 w8;
    u32 wc;
    s16 h10;
    u16 h12;
    u16 h14;
    u16 h16;
    u8 b18;
    u8 pad19[3];
    C20_020664AC c1c;
} D020664AC;

extern D020664AC g_0213AC24[];
extern S020664AC g_arm9_02176A10[];
extern u8 g_021710DC[];
extern u8 g_02173DC0[];

void func_arm9_020664AC(void)
{
    s32 i;
    D020664AC *base = g_0213AC24;
    S020664AC *s = g_arm9_02176A10;
    D020664AC *d = base;

    for (i = 0; i < 0x30; i++, s++, d++) {
        if ((s->w24 & 1) == 0) {
            sub_0201A154((u8 *)d, -1, 0x60);
        } else {
            d->h0 = s->h2;
            d->h2 = s->h6;
            d->h4 = s->h1e;
            d->w8 = s->w20;
            d->wc = s->w24;
            d->b18 = s->b29;
            d->h10 = s->h7a;
            d->h12 = s->h84;
            d->h14 = s->h86;
            d->h16 = s->h8c;
            d->c1c = s->cec;
        }
    }
    func_arm9_0201A0E8((s32)((u8 *)base + 0x1200), (s32)g_021710DC, 0x32c);
    func_arm9_0201A0E8((s32)((u8 *)base + 0x152c), (s32)g_02173DC0, 0x1000);
}
