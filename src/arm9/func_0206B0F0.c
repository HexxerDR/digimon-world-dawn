#include "types.h"

typedef struct Text0206B0F0 {
    u32 flags;          /* 0x00 */
    s16 x;              /* 0x04 */
    u8 pad6[4];
    s16 y;              /* 0x0A */
    u16 base;           /* 0x0C */
    u8 padE[4];
    s16 w;              /* 0x12 */
    s16 h;              /* 0x14 */
    u8 pad16[6];
    void *gfx;          /* 0x1C */
    void *map;          /* 0x20 */
    u8 pad24[4];
} Text0206B0F0;         /* 0x28 */

/* what func 0206AF00 is given */
typedef struct StatPanel0206B0F0 {
    u8 bg;              /* 0x00 */
    u8 state;           /* 0x01: bit 0 = in use, bit 1 = redraw */
    s16 x;              /* 0x02: tiles */
    s16 y;              /* 0x04 */
    s16 stats[4];       /* 0x06: change of each stat */
    s16 objX;           /* 0x0E */
    s16 objY;           /* 0x10 */
    u16 base;           /* 0x12 */
    u16 flags;          /* 0x14 */
    u8 pad16[2];
    Text0206B0F0 text[4]; /* 0x18 */
} StatPanel0206B0F0;    /* 0xB8 */

typedef struct Str0206B0F0 {
    u16 sign;           /* 0x17 = plus, 0x18 = minus */
    u16 digits[3];
} Str0206B0F0;

extern StatPanel0206B0F0 g_arm9_0217F0E8[2];

void sub_0204fe74(u8 bg, s16 x, s16 y, s32 w, s32 h, s32 a);
void sub_02051BC4(Text0206B0F0 *text);
void sub_0201A154(void *dst, s32 value, s32 size);
void *sub_0204a05c(u32 size);
s32 sub_02074384(s32 value);
void sub_0203d86c(s32 value, s32 digits, u16 *dst, s32 a);
void sub_020529DC(void);
void sub_0205294C(void);
void sub_020743d4(Str0206B0F0 *str);
void sub_02074410(Str0206B0F0 *str);
void sub_02051330(Text0206B0F0 *text);
void sub_02052A0C(Text0206B0F0 *text, Str0206B0F0 *str, u16 a, s32 max);
void sub_020525B0(Text0206B0F0 *text, s32 x, s32 y, u8 bg);
void sub_020529F4(void);
void sub_02052964(void);

void func_arm9_0206B0F0(void)
{
    s32 i;
    Str0206B0F0 *str;
    s32 minus;
    s16 value;
    StatPanel0206B0F0 *panel;

    panel = g_arm9_0217F0E8;
    for (i = 0; i < 2; panel++, i++) {
        if ((panel->state & 1) && (panel->state & 2)) {
            panel->state &= ~2;
            sub_0204fe74(panel->bg, panel->x, panel->y, 6, 10, 0);
            if (panel->text[0].w != 0 && panel->text[0].h != 0) {
                sub_02051BC4(&panel->text[0]);
                sub_0201A154(&panel->text[0], 0, sizeof(Text0206B0F0));
            }
            if (panel->stats[0] != 0) {
                value = panel->stats[0];
                minus = 0;
                if (value < 0) {
                    minus = 1;
                    value *= -1;
                }
                str = sub_0204a05c(sizeof(Str0206B0F0));
                sub_0203d86c(value, sub_02074384(value), str->digits, 0);
                if (minus) {
                    sub_020529DC();
                    str->sign = 0x18;
                } else {
                    sub_0205294C();
                    str->sign = 0x17;
                }
                sub_020743d4(str);
                panel->text[0].x = panel->objX;
                panel->text[0].y = panel->objY + 0x13;
                panel->text[0].base = panel->base;
                panel->text[0].w = 4;
                panel->text[0].h = 2;
                panel->text[0].gfx = sub_0204a05c(0x100);
                panel->text[0].map = sub_0204a05c(0x10);
                panel->text[0].flags = panel->flags | 8;
                sub_02051330(&panel->text[0]);
                sub_02052A0C(&panel->text[0], str, 0, 9999);
                sub_020525B0(&panel->text[0], panel->x, panel->y, panel->bg);
                if (minus) {
                    sub_020529F4();
                } else {
                    sub_02052964();
                }
            }
            if (panel->text[1].w != 0 && panel->text[1].h != 0) {
                sub_02051BC4(&panel->text[1]);
                sub_0201A154(&panel->text[1], 0, sizeof(Text0206B0F0));
            }
            if (panel->stats[1] != 0) {
                value = panel->stats[1];
                minus = 0;
                if (value < 0) {
                    minus = 1;
                    value *= -1;
                }
                str = sub_0204a05c(sizeof(Str0206B0F0));
                sub_0203d86c(value, sub_02074384(value), str->digits, 0);
                if (minus) {
                    sub_020529DC();
                    str->sign = 0x18;
                } else {
                    sub_0205294C();
                    str->sign = 0x17;
                }
                sub_02074410(str);
                panel->text[1].x = panel->objX;
                panel->text[1].y = panel->objY + 0x1b;
                panel->text[1].base = panel->base;
                panel->text[1].w = 4;
                panel->text[1].h = 2;
                panel->text[1].gfx = sub_0204a05c(0x100);
                panel->text[1].map = sub_0204a05c(0x10);
                panel->text[1].flags = panel->flags | 8;
                sub_02051330(&panel->text[1]);
                sub_02052A0C(&panel->text[1], str, 0, 9999);
                sub_020525B0(&panel->text[1], panel->x, panel->y + 2, panel->bg);
                if (minus) {
                    sub_020529F4();
                } else {
                    sub_02052964();
                }
            }
            if (panel->text[2].w != 0 && panel->text[2].h != 0) {
                sub_02051BC4(&panel->text[2]);
                sub_0201A154(&panel->text[2], 0, sizeof(Text0206B0F0));
            }
            if (panel->stats[2] != 0) {
                value = panel->stats[2];
                minus = 0;
                if (value < 0) {
                    minus = 1;
                    value *= -1;
                }
                str = sub_0204a05c(sizeof(Str0206B0F0));
                sub_0203d86c(value, sub_02074384(value), str->digits, 0);
                if (minus) {
                    sub_020529DC();
                    str->sign = 0x18;
                } else {
                    sub_0205294C();
                    str->sign = 0x17;
                }
                sub_02074410(str);
                panel->text[2].x = panel->objX;
                panel->text[2].y = panel->objY + 0x23;
                panel->text[2].base = panel->base;
                panel->text[2].w = 4;
                panel->text[2].h = 2;
                panel->text[2].gfx = sub_0204a05c(0x100);
                panel->text[2].map = sub_0204a05c(0x10);
                panel->text[2].flags = panel->flags | 8;
                sub_02051330(&panel->text[2]);
                sub_02052A0C(&panel->text[2], str, 0, 9999);
                sub_020525B0(&panel->text[2], panel->x, panel->y + 4, panel->bg);
                if (minus) {
                    sub_020529F4();
                } else {
                    sub_02052964();
                }
            }
            if (panel->text[3].w != 0 && panel->text[3].h != 0) {
                sub_02051BC4(&panel->text[3]);
                sub_0201A154(&panel->text[3], 0, sizeof(Text0206B0F0));
            }
            if (panel->stats[3] != 0) {
                value = panel->stats[3];
                minus = 0;
                if (value < 0) {
                    minus = 1;
                    value *= -1;
                }
                str = sub_0204a05c(sizeof(Str0206B0F0));
                sub_0203d86c(value, sub_02074384(value), str->digits, 0);
                if (minus) {
                    sub_020529DC();
                    str->sign = 0x18;
                } else {
                    sub_0205294C();
                    str->sign = 0x17;
                }
                sub_02074410(str);
                panel->text[3].x = panel->objX;
                panel->text[3].y = panel->objY + 0x2b;
                panel->text[3].base = panel->base;
                panel->text[3].w = 4;
                panel->text[3].h = 2;
                panel->text[3].gfx = sub_0204a05c(0x100);
                panel->text[3].map = sub_0204a05c(0x10);
                panel->text[3].flags = panel->flags | 8;
                sub_02051330(&panel->text[3]);
                sub_02052A0C(&panel->text[3], str, 0, 9999);
                sub_020525B0(&panel->text[3], panel->x, panel->y + 6, panel->bg);
                if (minus) {
                    sub_020529F4();
                } else {
                    sub_02052964();
                }
            }
        }
    }
}
