#include "types.h"

/* DWDS struct ScreenCopy */
typedef struct {
    u8 bg;
    s16 unk2;
    s16 unk4;
    s16 x;
    s16 y;
    s16 srcX;
    s16 srcY;
    s16 width;
    s16 height;
    u16 *src;
    s16 srcWidth;
    s16 srcHeight;
} ScreenCopy;

/* The text window block, 0x28 bytes (as in matched 0x02051724); its flags are 32 bits wide. */
typedef struct {
    u32 flags;     /* 0x00 */
    s16 bg;        /* 0x04 */
    s16 h6;
    s16 h8;
    s16 tile;      /* 0x0a */
    s16 palette;   /* 0x0c */
    s16 he;
    s16 h10;
    s16 width;     /* 0x12 */
    s16 height;    /* 0x14 */
    s16 h16;
    s16 h18;
    u32 pixels;    /* 0x1c */
    u32 map;       /* 0x20 */
    s32 w24;
} TextWindow;

extern void sub_02051BC4(TextWindow *);
extern void sub_0201A154(TextWindow *, s32, s32);
extern void sub_0204a3d0(ScreenCopy *);
extern void sub_0204a3a4(ScreenCopy *);
extern void sub_020529ac(void);
extern s32 sub_0203df2c(s32);
extern u32 sub_0204A05C(u32 a);
extern void sub_02051330(TextWindow *);
extern s32 sub_02052a0c(TextWindow *, s32, s32, s32);
extern void sub_02052474(s32, s32, TextWindow *);
extern void sub_020529c4(void);

void func_arm9_020673DC(s32 id, TextWindow *o, s32 bg, s32 tile, u16 palette, u16 flags)
{
    ScreenCopy c;
    s32 text;

    if (o->width != 0 && o->height != 0) {
        sub_02051BC4(o);
        sub_0201A154(o, 0, sizeof(TextWindow));
    }
    c.bg = bg;
    c.unk2 = 0;
    c.unk4 = 0;
    c.x = 0x12;
    c.y = 0xf;
    c.srcX = 0;
    c.srcY = 0;
    c.width = 0xc;
    c.height = 4;
    c.src = NULL;
    c.srcWidth = 0x20;
    c.srcHeight = 0x20;
    if (flags & 1) {
        sub_0204a3d0(&c);
    } else {
        sub_0204a3a4(&c);
    }
    sub_020529ac();
    text = sub_0203df2c(id);
    o->bg = bg;
    o->tile = tile + 1;
    o->palette = palette;
    o->width = 0xc;
    o->height = 4;
    o->pixels = sub_0204A05C(0x600);
    o->map = sub_0204A05C(0x60);
    o->flags = flags;
    sub_02051330(o);
    sub_02052a0c(o, text, 0, 0x270f);
    sub_02052474(0x12, 0xf, o);
    sub_020529c4();
}
