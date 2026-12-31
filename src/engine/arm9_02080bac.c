/* arm9 0x02080BAC-0x02081D00, 25 functions: touch screen and debug text. From src/arm9/func_<ADDR>.c;
 * 0208113C written from the ROM. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"

typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} TPData;
double sub_02025590(double, double); /* atan2 of the C library */
/* The float versions in the C library's math header are inline: atan2f calls atan2, sqrtf the runtime's _fsqrt. */
static inline float atan2f(float y, float x) { return sub_02025590(y, x); }
static inline float sqrtf(float x) { return sub_020287b0(x); }
typedef struct {
    u16 h0;
    u8 pad2[2];
    void *w4;
    void *w8;
    u8 padc[8];
    s16 h14;
    u8 pad16[2];
} Blk020811AC;
extern s32 sub_0201c47c(char *, u32, const char *, char *);

/* what the text layer is drawn with */
typedef struct {
    u16 color;       /* palette number; bit 8 = blink */
    s16 fixedColor;  /* -1 = 02081B24 takes its argument */
    s32 layer;       /* 0-3 = BG0-BG3 of engine A, 4-7 = of engine B */
} TextSettings;

#include "../src/engine/arm9_02080bac_data.inc" /* the two tables, read from the ROM */
TextSettings D_02126F94 = { 7, -1, 7 };

/* uninitialised: defined from the highest address down */
u16 D_021EDB70[24][32];  /* screen of the text layer */
TouchVars D_021EDB1C;

void func_arm9_02080BAC(void);
void func_arm9_02080BE0(void);
s32 func_arm9_02080CE8(TouchState *p);
s32 func_arm9_02080D48(TouchState *p);
void func_arm9_02080DA8(TouchState *s, u16 cur);
void func_arm9_02081110(void);
void func_arm9_0208112C(s32 v);
u16 func_arm9_0208113C(void);
u16 func_arm9_0208114C(void);
u16 func_arm9_0208115C(void);
u16 func_arm9_0208116C(void);
u16 func_arm9_0208117C(void);
u16 func_arm9_0208118C(void);
u16 func_arm9_0208119C(void);
void func_arm9_020811AC(void);
void func_arm9_020819B8(void);
void func_arm9_02081A18(void);
void func_arm9_02081A34(void);
void func_arm9_02081B24(s16 a);
u16 func_arm9_02081B40(void);
void func_arm9_02081B50(s32 a, s32 b, const char *fmt, ...);
void func_arm9_02081BDC(s32 x, s32 y, u8 *p);
void func_arm9_02081C98(s32 a);
void func_arm9_02081CC4(void);
void func_arm9_02081CDC(void);

/* 0x02080BAC */
void func_arm9_02080BAC(void)
{
    u32 buf[2];
    sub_0200cfe4();
    if (sub_0200cf38(buf) == 0) {
        sub_02006fdc();
    }
    sub_0200cdf0(buf);
    func_arm9_02081110();
}

/* 0x02080BE0 */
/* The touch screen's task (DWDS tickTouch). */
void func_arm9_02080BE0(void)
{
    TPData raw;
    TPData point;

    do {
        sub_0200cd50();
    } while (sub_0200ccf8(&raw) != 0);
    sub_0200c790(&point, &raw);
    if (point.touch != 0) {
        switch (point.validity) {
        case 0:
            D_021EDB1C.touch.prevX = D_021EDB1C.touch.x;
            D_021EDB1C.touch.prevY = D_021EDB1C.touch.y;
            D_021EDB1C.touch.x = point.x;
            D_021EDB1C.touch.y = point.y;
            D_021EDB1C.touch.offsetX = point.x + D_021EDB1C.touch.xOffset;
            D_021EDB1C.touch.offsetY = point.y + D_021EDB1C.touch.yOffset;
            break;
        case 1:
            D_021EDB1C.touch.prevY = D_021EDB1C.touch.y;
            D_021EDB1C.touch.y = point.y;
            D_021EDB1C.touch.offsetY = point.y + D_021EDB1C.touch.yOffset;
            break;
        case 2:
            D_021EDB1C.touch.prevX = D_021EDB1C.touch.x;
            D_021EDB1C.touch.x = point.x;
            D_021EDB1C.touch.offsetX = point.x + D_021EDB1C.touch.xOffset;
            break;
        case 3:
            break;
        }
    }
    if (D_021EDB1C.disabled == 0) {
        func_arm9_02080DA8(&D_021EDB1C.touch, point.touch);
    }
}

/* 0x02080CE8 */
s32 func_arm9_02080CE8(TouchState *p) {
    s32 dx;
    s32 dy;
    s32 ret;
    if (p->pressed != 0) {
        dx = (s16)(p->x - p->doubleTapX);
        dy = (s16)(p->y - p->doubleTapY);
        ret = 0;
        if (dx < 0) {
            dx = -dx;
        }
        if (dx <= 8) {
            if (dy < 0) {
                dy = -dy;
            }
            if (dy <= 8) {
                ret = 1;
            }
        }
        return ret;
    }
    return 0;
}

/* 0x02080D48 */
s32 func_arm9_02080D48(TouchState *p)
{
    s32 dx;
    s32 dy;
    s32 ret;

    if (p->released != 0) {
        dx = (s16)(p->x - p->tapX);
        dy = (s16)(p->y - p->tapY);
        ret = 0;
        if (dx < 0) {
            dx = -dx;
        }
        if (dx <= 8) {
            if (dy < 0) {
                dy = -dy;
            }
            if (dy <= 8) {
                ret = 1;
            }
        }
        return ret;
    }
    return 0;
}

#define PI 3.141592653589793
/* 0x02080DA8 */
void func_arm9_02080DA8(TouchState *s, u16 cur)
{
    float rad;
    u16 ang;

    s->prevHeld = s->held;
    s->held = cur;
    s->pressed = ~s->prevHeld & s->held;
    s->released = ~s->held & s->prevHeld;

    if (s->held != s->prevHeld) {
        s->holdFrames = 0;
    } else {
        if (s->holdFrames < 0x10) {
            s->holdFrames++;
        }
    }
    s->fastRepeat = (s->holdFrames >= 0x10) ? s->held : s->pressed;

    if (s->held != s->prevHeld) {
        s->longHoldFrames = 0;
    } else if (s->holdFrames >= 0x10) {
        if (s->longHoldFrames < 0x3c) {
            s->longHoldFrames++;
        }
    }
    s->longHeld = (s->longHoldFrames >= 0x3c) ? s->held : 0;

    if (s->held != s->prevHeld) {
        s->repeatFrames = 0;
    } else if (s->holdFrames >= 0x10) {
        s->repeatFrames++;
    }
    s->repeat = (s->repeatFrames >= 4) ? s->held : s->pressed;
    if (s->repeatFrames >= 4) {
        s->repeatFrames = 0;
    }

    switch (s->doubleTapState) {
    case 0:
        if (s->pressed != 0) {
            s->doubleTapX = s->x;
            s->doubleTapY = s->y;
            s->doubleTapFrames = 0;
            s->doubleTapState = 1;
        }
        break;
    case 1:
        s->doubleTapFrames++;
        if (s->doubleTapFrames > 0x14) {
            s->doubleTapFrames = 0;
            s->doubleTapState = 0;
        } else if (func_arm9_02080CE8(s) != 0) {
            s->doubleTap = s->pressed;
            s->doubleTapFrames = 0;
            s->doubleTapState = 2;
        }
        break;
    case 2:
        s->doubleTap = 0;
        s->doubleTapFrames = 0;
        s->doubleTapState = 0;
        break;
    }

    switch (s->tapState) {
    case 0:
        if (s->pressed != 0) {
            s->tapX = s->x;
            s->tapY = s->y;
            s->tapOffsetX = s->offsetX;
            s->tapOffsetY = s->offsetY;
            s->tapFrames = 0;
            s->tapState = 1;
        }
        break;
    case 1:
        s->tapFrames++;
        if (s->tapFrames > 0x14) {
            s->tapFrames = 0;
            s->tapState = 0;
        } else if (func_arm9_02080D48(s) != 0) {
            s->tap = s->released;
            s->tapFrames = 0;
            s->tapState = 2;
        }
        break;
    case 2:
        s->tap = 0;
        s->tapFrames = 0;
        s->tapState = 0;
        break;
    }

    if (s->released != 0) {
        rad = atan2f(s->y - s->prevY, s->x - s->prevX);
        ang = sub_02082060(rad * (180.0 / PI), 0);
        s->flickSpeed = sqrtf((s->prevX - s->x) * (s->prevX - s->x) + (s->prevY - s->y) * (s->prevY - s->y));
        s->flickAngle = ang;
        s->flick = s->flickSpeed > 10;
    } else {
        s->flick = 0;
    }
}

/* 0x02081110 */
void func_arm9_02081110(void)
{
    sub_02007528(&D_021EDB1C.touch, 0, 0x50);
}

/* 0x0208112C */
void func_arm9_0208112C(s32 v)
{
    D_021EDB1C.disabled = v;
}

/* 0x0208113C: no C in src, written from the ROM */
u16 func_arm9_0208113C(void)
{
    return D_021EDB1C.touch.held;
}

/* 0x0208114C */
u16 func_arm9_0208114C(void)
{
    return D_021EDB1C.touch.pressed;
}

/* 0x0208115C */
u16 func_arm9_0208115C(void)
{
    return D_021EDB1C.touch.released;
}

/* 0x0208116C */
u16 func_arm9_0208116C(void)
{
    return D_021EDB1C.touch.repeat;
}

/* 0x0208117C */
u16 func_arm9_0208117C(void)
{
    return D_021EDB1C.touch.tap;
}

/* 0x0208118C */
u16 func_arm9_0208118C(void)
{
    return D_021EDB1C.touch.x;
}

/* 0x0208119C */
u16 func_arm9_0208119C(void)
{
    return D_021EDB1C.touch.y;
}

/* 0x020811AC */
void func_arm9_020811AC(void)
{
    Blk020811AC blk = {0};
    u32 t;

    func_arm9_02081A18();
    if (D_0214C328 != 0) {
        sub_02005ce4(D_021EDB70, 0x600);
    }

    /* mode 0: BG engine A, DISPCNT bit 8 */
    if (D_02126F94.layer == 0) {
        sub_02000e3c(1, 0, 0);
        sub_02001fcc(0x40);
        t = reg_G2_BG0CNT;
        t = (t & 0x43) | 0x400;
        reg_G2_BG0CNT = t;
        t = reg_G2_BG0CNT;
        t &= ~3;
        reg_G2_BG0CNT = t;
        reg_G2_BG0OFS = 0;
        if (D_0214C328 != 0) {
            blk.w4 = D_02127194;
            blk.w8 = sub_02002500();
            blk.h14 = 0x2000;
            sub_02049f5c(&blk);
            blk.w4 = D_021EDB70;
            blk.w8 = sub_020027c0();
            blk.h14 = 0x600;
            sub_02049f5c(&blk);
            sub_0204cba0(0, 0x1f8, D_02126F9C);
        } else {
            sub_02003434(D_021EDB70, 0, 0x600);
            sub_020030f4(D_02127194, 0, 0x2000);
            sub_02003758(D_02126F9C, 0, 0x1f8);
        }
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x100;
    }

    /* mode 1: BG engine A, DISPCNT bit 9 */
    if (D_02126F94.layer == 1) {
        sub_02000e3c(1, 0, 0);
        sub_02001fcc(0x40);
        t = reg_G2_BG1CNT;
        t = (t & 0x43) | 0x400;
        reg_G2_BG1CNT = t;
        t = reg_G2_BG1CNT;
        t &= ~3;
        reg_G2_BG1CNT = t;
        reg_G2_BG1OFS = 0;
        if (D_0214C328 != 0) {
            blk.w4 = D_02127194;
            blk.w8 = sub_020024ac();
            blk.h14 = 0x2000;
            sub_02049f5c(&blk);
            blk.w4 = D_021EDB70;
            blk.w8 = sub_0200276c();
            blk.h14 = 0x600;
            sub_02049f5c(&blk);
            sub_0204cba0(0, 0x1f8, D_02126F9C);
        } else {
            sub_02003364(D_021EDB70, 0, 0x600);
            sub_02003024(D_02127194, 0, 0x2000);
            sub_02003758(D_02126F9C, 0, 0x1f8);
        }
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x200;
    }

    /* mode 2: BG engine A, DISPCNT bit 10 */
    if (D_02126F94.layer == 2) {
        sub_02000e3c(1, 0, 0);
        sub_02001fcc(0x40);
        t = reg_G2_BG2CNT;
        t = (t & 0x43) | 0x400;
        reg_G2_BG2CNT = t;
        t = reg_G2_BG2CNT;
        t &= ~3;
        reg_G2_BG2CNT = t;
        reg_G2_BG2OFS = 0;
        if (D_0214C328 != 0) {
            blk.w4 = D_02127194;
            blk.w8 = sub_02002434();
            blk.h14 = 0x2000;
            sub_02049f5c(&blk);
            blk.w4 = D_021EDB70;
            blk.w8 = sub_020026c0();
            blk.h14 = 0x600;
            sub_02049f5c(&blk);
            sub_0204cba0(0, 0x1f8, D_02126F9C);
        } else {
            sub_02003294(D_021EDB70, 0, 0x600);
            sub_02002f54(D_02127194, 0, 0x2000);
            sub_02003758(D_02126F9C, 0, 0x1f8);
        }
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x400;
    }

    /* mode 3: BG engine A, DISPCNT bit 11 */
    if (D_02126F94.layer == 3) {
        sub_02000e3c(1, 0, 0);
        sub_02001fcc(0x40);
        t = reg_G2_BG3CNT;
        t = (t & 0x43) | 0x400;
        reg_G2_BG3CNT = t;
        t = reg_G2_BG3CNT;
        t &= ~3;
        reg_G2_BG3CNT = t;
        reg_G2_BG3OFS = 0;
        if (D_0214C328 != 0) {
            blk.w4 = D_02127194;
            blk.w8 = sub_0200238c();
            blk.h14 = 0x2000;
            sub_02049f5c(&blk);
            blk.w4 = D_021EDB70;
            blk.w8 = sub_020025b4();
            blk.h14 = 0x600;
            sub_02049f5c(&blk);
            sub_0204cba0(0, 0x1f8, D_02126F9C);
        } else {
            sub_020031c4(D_021EDB70, 0, 0x600);
            sub_02002e84(D_02127194, 0, 0x2000);
            sub_02003758(D_02126F9C, 0, 0x1f8);
        }
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x800;
    }

    /* mode 4: BG engine B, DISPCNT bit 8 */
    if (D_02126F94.layer == 4) {
        sub_02000e20(0);
        sub_020016d8(0x80);
        t = reg_G2S_DB_BG0CNT;
        t = (t & 0x43) | 0x400;
        reg_G2S_DB_BG0CNT = t;
        t = reg_G2S_DB_BG0CNT;
        t &= ~3;
        reg_G2S_DB_BG0CNT = t;
        reg_G2S_DB_BG0OFS = 0;
        if (D_0214C328 != 0) {
            blk.w4 = D_02127194;
            blk.w8 = sub_020024e0();
            blk.h14 = 0x2000;
            sub_02049f5c(&blk);
            blk.w4 = D_021EDB70;
            blk.w8 = sub_020027a0();
            blk.h14 = 0x600;
            sub_02049f5c(&blk);
            sub_0204cbb4(0, 0x1f8, D_02126F9C);
        } else {
            sub_020033cc(D_021EDB70, 0, 0x600);
            sub_0200308c(D_02127194, 0, 0x2000);
            sub_020036f0(D_02126F9C, 0, 0x1f8);
        }
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | 0x100;
    }

    /* mode 5: BG engine B, DISPCNT bit 9 */
    if (D_02126F94.layer == 5) {
        sub_02000e20(0);
        sub_020016d8(0x80);
        t = reg_G2S_DB_BG1CNT;
        t = (t & 0x43) | 0x400;
        reg_G2S_DB_BG1CNT = t;
        t = reg_G2S_DB_BG1CNT;
        t &= ~3;
        reg_G2S_DB_BG1CNT = t;
        reg_G2S_DB_BG1OFS = 0;
        if (D_0214C328 != 0) {
            blk.w4 = D_02127194;
            blk.w8 = sub_0200248c();
            blk.h14 = 0x2000;
            sub_02049f5c(&blk);
            blk.w4 = D_021EDB70;
            blk.w8 = sub_0200274c();
            blk.h14 = 0x600;
            sub_02049f5c(&blk);
            sub_0204cbb4(0, 0x1f8, D_02126F9C);
        } else {
            sub_020032fc(D_021EDB70, 0, 0x600);
            sub_02002fbc(D_02127194, 0, 0x2000);
            sub_020036f0(D_02126F9C, 0, 0x1f8);
        }
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | 0x200;
    }

    /* mode 6: BG engine B, DISPCNT bit 10 */
    if (D_02126F94.layer == 6) {
        sub_02000e20(0);
        sub_020016d8(0x80);
        t = reg_G2S_DB_BG2CNT;
        t = (t & 0x43) | 0x400;
        reg_G2S_DB_BG2CNT = t;
        t = reg_G2S_DB_BG2CNT;
        t &= ~3;
        reg_G2S_DB_BG2CNT = t;
        reg_G2S_DB_BG2OFS = 0;
        if (D_0214C328 != 0) {
            blk.w4 = D_02127194;
            blk.w8 = sub_020023ec();
            blk.h14 = 0x2000;
            sub_02049f5c(&blk);
            blk.w4 = D_021EDB70;
            blk.w8 = sub_02002640();
            blk.h14 = 0x600;
            sub_02049f5c(&blk);
            sub_0204cbb4(0, 0x1f8, D_02126F9C);
        } else {
            sub_0200322c(D_021EDB70, 0, 0x600);
            sub_02002eec(D_02127194, 0, 0x2000);
            sub_020036f0(D_02126F9C, 0, 0x1f8);
        }
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | 0x400;
    }

    /* mode 7: BG engine B, DISPCNT bit 11 */
    if (D_02126F94.layer != 7) {
        return;
    }
    sub_02000e20(0);
    sub_020016d8(0x80);
    t = reg_G2S_DB_BG3CNT;
    t = (t & 0x43) | 0x400;
    reg_G2S_DB_BG3CNT = t;
    t = reg_G2S_DB_BG3CNT;
    t &= ~3;
    reg_G2S_DB_BG3CNT = t;
    reg_G2S_DB_BG3OFS = 0;
    if (D_0214C328 != 0) {
        blk.w4 = D_02127194;
        blk.w8 = sub_0200233c();
        blk.h14 = 0x2000;
        sub_02049f5c(&blk);
        blk.w4 = D_021EDB70;
        blk.w8 = sub_02002534();
        blk.h14 = 0x600;
        sub_02049f5c(&blk);
        sub_0204cbb4(0, 0x1f8, D_02126F9C);
    } else {
        sub_0200315c(D_021EDB70, 0, 0x600);
        sub_02002e1c(D_02127194, 0, 0x2000);
        sub_020036f0(D_02126F9C, 0, 0x1f8);
    }
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | 0x800;
}

/* 0x020819B8 */
void func_arm9_020819B8(void)
{
    s32 v;

    v = D_02126F94.layer;
    if (v >= 0 && v <= 3) {
        sub_020074a4(0, (void *)0x6000000, 0x80000);  /* BG memory of engine A */
    }
    v = D_02126F94.layer;
    if (v >= 4 && v <= 7) {
        sub_020074a4(0, (void *)0x6200000, 0x20000);  /* BG memory of engine B */
    }
    sub_020014f8();
}

/* 0x02081A18 */
void func_arm9_02081A18(void)
{
    sub_020074a4(0, D_021EDB70, 0x600);
}

/* 0x02081A34 */
void func_arm9_02081A34(void)
{
    u32 k;

    sub_02005ce4(D_021EDB70, 0x600);
    k = D_02126F94.layer;
    switch (k) {
    case 0:
        sub_02003434(D_021EDB70, 0, 0x600);
        break;
    case 1:
        sub_02003364(D_021EDB70, 0, 0x600);
        break;
    case 2:
        sub_02003294(D_021EDB70, 0, 0x600);
        break;
    case 3:
        sub_020031c4(D_021EDB70, 0, 0x600);
        break;
    case 4:
        sub_020033cc(D_021EDB70, 0, 0x600);
        break;
    case 5:
        sub_020032fc(D_021EDB70, 0, 0x600);
        break;
    case 6:
        sub_0200322c(D_021EDB70, 0, 0x600);
        break;
    case 7:
        sub_0200315c(D_021EDB70, 0, 0x600);
        break;
    }
    func_arm9_02081A18();
}

/* 0x02081B24 */
void func_arm9_02081B24(s16 a)
{
    s16 t = D_02126F94.fixedColor;
    if (t >= 0) {
        D_02126F94.color = t;
    } else {
        D_02126F94.color = a;
    }
}

/* 0x02081B40 */
u16 func_arm9_02081B40(void)
{
    return D_02126F94.color;
}

/* 0x02081B50: printf to the text layer; the entry is the push of r0-r3 in front of 02081B54 */
void func_arm9_02081B50(s32 a, s32 b, const char *fmt, ...)
{
    char buf[0x24];
    char *ap;

    if (func_arm9_02081B40() & 0x100)
    {
        if ((sub_02080b9c() / 30) & 1)
        {
            return;
        }
    }
    ap = (char *)(((u32)&fmt) & ~3) + 4;
    sub_0201c47c(buf, 0x21, fmt, ap);
    func_arm9_02081BDC(a, b, (u8 *)buf);
}

/* 0x02081BDC */
void func_arm9_02081BDC(s32 x, s32 y, u8 *p)
{
    u16 attr;
    u8 c;

    if (x < 0) {
        return;
    }
    if (x >= 0x20) {
        return;
    }
    if (y < 0) {
        return;
    }
    if (y >= 0x18) {
        return;
    }
    if (func_arm9_02081B40() & 0x100) {
        s32 q = sub_02080b9c() / 30;
        if (q & 1) {
            return;
        }
    }
    c = *p;
    if (c == 0) {
        return;
    }
    attr = ((u32)D_02126F94.color << 24) >> 12;
    do {
        D_021EDB70[y][x] = (u16)(c | attr);
        x = (s16)(x + 1);
        if (x >= 0x20) {
            return;
        }
        p++;
        c = *p;
    } while (c != 0);
}

/* 0x02081C98 */
void func_arm9_02081C98(s32 a)
{
    D_02126F94.layer = a;
    func_arm9_020811AC();
    sub_02082320(func_arm9_02081A34, 0xF00A);
}

/* 0x02081CC4 */
void func_arm9_02081CC4(void)
{
    sub_0208244c(0xF00A);
    func_arm9_020819B8();
}

/* 0x02081CDC */
void func_arm9_02081CDC(void)
{
    sub_0208244c(0xF00A);
    D_02126F94.fixedColor = -1;
}
