#include "types.h"
#include "nitro_hwreg.h"
extern void func_ov03_0224B25C(void);

/* newer-version name: DWCi_FNTlFormBgEx */

typedef volatile u16 vu16;

typedef struct {
    u8 pad00[0x20];
    void *f20;
    void *f24;
    s32 f28;
    s32 f2c;
    void *buffer;
    void *task;
} Ov03Text;

extern u8 *data_02253BA4;
extern u8 data_02250274[];
extern u8 data_02250276[];
extern u16 data_02250270[];

void *sub_0224bb48(s32, s32);
void sub_020c8b78(void *, void *, s32, s32, s32);
void *sub_020027a0(void);
void *sub_020027c0(void);
void sub_020c8a24(void *, s32, s32, s32, s32, s32, s32, s32);
void sub_0224b01c(s32, s32);
s32 sub_0224cd08(s32, void *, s32, s32);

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

Ov03Text *func_ov03_0224B334(s32 screen, s32 font)
{
    Ov03Text *text;
    u16 height;
    u16 width;
    void *scr;

    height = *(u16 *)(data_02250276 + screen * 4);
    width = *(u16 *)(data_02250274 + screen * 4);
    text = (Ov03Text *)(data_02253BA4 + 0x718 + screen * 0x38);
    text->buffer = sub_0224bb48((s32)((width * height) << 5), 0x20);
    if (screen == 1) {
        reg_G2S_DB_BG0CNT &= ~0x40;
        reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0xc00;
    } else {
        reg_G2_BG0CNT &= ~0x40;
        reg_G2_BG0CNT = (reg_G2_BG0CNT & 0x43) | 0xc00;
    }
    sub_020c8b78(text, text->buffer, width, height, 4);
    TextCanvasInit((TextCanvas *)&text->f20, text, data_02253BA4 + font * 0xc, 1, 1);
    if (screen == 1) {
        scr = sub_020027a0();
    } else {
        scr = sub_020027c0();
    }
    sub_020c8a24(scr, width, height, 0, 0, 0x20, data_02250270[screen], 0xf);
    sub_0224b01c((s32)text, 0);
    text->task = (void *)sub_0224cd08(1, (void *)func_ov03_0224B25C, (s32)(data_02253BA4 + 0x794 + screen), 200);
    return text;
}

