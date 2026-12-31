#include "types.h"

// DWCi_FNTlFormEx-like (dwcutilui font.c)
typedef void (*Ov03Fn)(void *, s32);

extern u8 *data_02253BA4;
extern void *sub_0224aabc(s32);
extern s32 sub_0224c6ac(s32, s32, s32, u32 *);
extern s32 sub_020c8958(s32, s32);
extern void sub_020c8ae8(void *, u8 *, s32, s32, s32);

typedef struct TextCanvas {
    void *canvas;
    void *font;
    s32 hSpace;
    s32 vSpace;
} TextCanvas;

static inline void TextCanvasInit(TextCanvas *tc, void *cc, void *font, s32 hs, s32 vs)
{
    tc->canvas = cc;
    tc->font = font;
    tc->hSpace = hs;
    tc->vSpace = vs;
}

void *func_ov03_0224B4E8(s32 a, s32 b, s32 c, s32 d, s32 *out, s32 e)
{
    u8 *s;
    u8 *base;
    u32 charName;

    s = (u8 *)sub_0224aabc(*(s32 *)(data_02253BA4 + 0x788));
    s[0x36] = b;
    s[0x37] = c;
    *(s32 *)(s + 0x30) = sub_0224c6ac(a, b * c, d, &charName);
    *(u16 *)(s + 0x34) = charName;
    *out = sub_020c8958(b, c);
    base = (u8 *)(a == 1 ? 0x6600000 : 0x6400000);
    base += charName * 0x80;
    sub_020c8ae8(s, base, b, c, 4);
    ((Ov03Fn)*(s32 *)(s + 0x18))(s, 0);
    TextCanvasInit((TextCanvas *)(s + 0x20), s, data_02253BA4 + e * 12, 1, 1);
    return s;
}

