#include "types.h"

/* NitroSystem g2d font (libref hgss g2d_internal.h) */
typedef struct {
    s8 left;
    u8 glyphWidth;
    s8 charWidth;
} NNSG2dCharWidths;

typedef struct {
    u8 fontType;
    s8 linefeed;
    u16 alterCharIndex;
} NNSG2dFontInformation;

typedef struct {
    NNSG2dFontInformation *pRes;
    void *cbCharCode;
    u16 isOldVer;
} NNSG2dFont;

extern NNSG2dFont *data_02253BA4;
extern u16 sub_020c84ac(NNSG2dFont *, u16);
extern NNSG2dCharWidths *sub_020c8448(NNSG2dFont *, u16);
extern void sub_0224b134(s32, s32, s32, s32, s32, s32);

void func_ov03_0224B06C(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, u16 *p, s32 n)
{
    NNSG2dFont *font;
    NNSG2dCharWidths *cw;
    u16 idx;
    s32 v;

    while (*p != 0) {
        font = &data_02253BA4[n];
        idx = sub_020c84ac(font, *p);
        if (idx == 0xffff) {
            idx = font->pRes->alterCharIndex;
        }
        cw = sub_020c8448(font, idx);
        if (font->isOldVer != 0) {
            v = cw->left + cw->glyphWidth;
        } else {
            v = cw->charWidth;
        }
        sub_0224b134(a0, a1 + ((a4 - v) >> 1), a2, a3, *p, n);
        p++;
        a1 += a4;
    }
}
