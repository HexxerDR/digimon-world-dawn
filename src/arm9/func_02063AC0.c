#include "types.h"

typedef union Fx02063AC0 {
    s32 all;
    struct {
        u16 frac;
        s16 whole;
    } part;
} Fx02063AC0;

typedef struct Frame02063AC0 {
    u16 unk0;
    u16 unk2;
    u16 w;              /* 0x04 */
    u16 h;              /* 0x06 */
    u16 unk8;
    u16 ha;             /* 0x0A */
} Frame02063AC0;

typedef struct Trail02063AC0 {
    Fx02063AC0 x[80];   /* 0x000 */
    Fx02063AC0 y[80];   /* 0x140 */
    u16 dir[80];        /* 0x280 */
    u16 h320;
    u16 h322;
    u16 h324;
    u16 speed;          /* 0x326 */
    u32 steps;          /* 0x328 */
} Trail02063AC0;

typedef struct Unit02063AC0 {
    Fx02063AC0 x;       /* 0x00 */
    Fx02063AC0 y;       /* 0x04 */
    u8 pad8[8];
    s32 vx;             /* 0x10 */
    s32 vy;             /* 0x14 */
    u8 pad18[4];
    s16 mode;           /* 0x1C */
    u8 pad1e[6];
    u32 flags;          /* 0x24 */
    u8 pad28[2];
    u16 halfW;          /* 0x2A */
    u16 halfH;          /* 0x2C */
    u8 pad2e[0x46];
    u16 h74;
    u8 pad76[2];
    u16 h78;
    s16 dir;            /* 0x7A */
    u8 pad7c[0x18];
    s32 anim;           /* 0x94 */
    Frame02063AC0 *frame;   /* 0x98 */
    u8 pad9c[4];
    u8 sides;           /* 0xA0 */
    u8 padA1[0x53];
    Trail02063AC0 *trail;   /* 0xF4 */
    u8 padF8[0x38];
} Unit02063AC0;

extern Trail02063AC0 g_arm9_021710DC;
extern u8 g_arm9_02217345;
extern Unit02063AC0 g_arm9_02176A10[];
extern u16 g_arm9_02170F38[];

s32 func_arm9_0202EAFC(s16 flag);
void sub_02062a40(Unit02063AC0 *unit);
void sub_02062bb4(Unit02063AC0 *unit);
Frame02063AC0 *sub_02062440(s32 anim, u16 dir, u16 *a);
u32 sub_02080abc(void);
void sub_0203e8ec(s32 a, s16 b);
void sub_02062a64(Unit02063AC0 *unit, u8 dir);

void func_arm9_02063AC0(Unit02063AC0 *unit)
{
    Fx02063AC0 dx;
    Fx02063AC0 dy;
    s32 vx;
    s32 vy;
    s32 i;
    s16 x;
    s16 y;
    s16 otherY;
    s16 otherX;
    s16 w;
    s16 h;
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
    u8 dir;
    Unit02063AC0 *other;
    u8 side;

    unit->trail = &g_arm9_021710DC;
    unit->vx = 0;
    unit->vy = 0;
    if (func_arm9_0202EAFC(0xc2c) == 0 && func_arm9_0202EAFC(0xbb9) == 0) {
        sub_02062a40(unit);
    }
    if ((unit->flags & 0x4000) == 0) {
        sub_02062bb4(unit);
    }
    if ((unit->flags & 0x8000) == 0) {
        unit->frame = sub_02062440(unit->anim, unit->dir, &unit->h78);
        unit->h74 = unit->frame->ha;
    }
    unit->halfW = unit->frame->w >> 1;
    unit->halfH = unit->frame->h >> 1;

    if (unit->mode == 1) {
        if (unit->trail->speed < 20) {
            unit->trail->speed++;
        } else {
            unit->trail->speed = 20;
        }
    } else if (unit->mode == 2) {
        if (unit->trail->speed < 10) {
            unit->trail->speed++;
        } else {
            unit->trail->speed = 10;
        }
    }

    dx.all = unit->x.all - unit->trail->x[0].all;
    if (dx.all < 0) {
        dx.all *= -1;
    }
    dy.all = unit->y.all - unit->trail->y[0].all;
    if (dy.all < 0) {
        dy.all *= -1;
    }
    vx = unit->vx;
    if (vx < 0) {
        vx *= -1;
    }
    vy = unit->vy;
    if (vy < 0) {
        vy *= -1;
    }
    if ((dx.part.whole != 0 || dy.part.whole != 0) && (vx != 0 || vy != 0)) {
        unit->trail->steps++;
        if (unit->trail->speed > unit->trail->h320) {
            unit->trail->h320++;
        } else if (unit->trail->speed < unit->trail->h320) {
            unit->trail->h320--;
        }
        if (unit->trail->speed * 2 > unit->trail->h322) {
            unit->trail->h322++;
        } else if (unit->trail->speed * 2 < unit->trail->h322) {
            unit->trail->h322--;
        }
        if (unit->trail->speed * 3 > unit->trail->h324) {
            unit->trail->h324++;
        } else if (unit->trail->speed * 3 < unit->trail->h324) {
            unit->trail->h324--;
        }
        for (i = 79; i > 0; i--) {
            unit->trail->x[i].all = unit->trail->x[i - 1].all;
            unit->trail->y[i].all = unit->trail->y[i - 1].all;
            unit->trail->dir[i] = unit->trail->dir[i - 1];
        }
        unit->trail->x[0].all = unit->x.all;
        unit->trail->y[0].all = unit->y.all;
        unit->trail->dir[0] = unit->dir;
    }

    if (g_arm9_02217345 == 0) {
        return;
    }
    if ((sub_02080abc() & 1) == 0) {
        return;
    }
    if (func_arm9_0202EAFC(0xc2c) != 0) {
        return;
    }

    x = unit->x.part.whole;
    y = unit->y.part.whole;
    dir = 0;
    other = g_arm9_02176A10;
    for (i = 0; i < 48; i++, other++) {
        if ((other->flags & 1) != 0 && (other->flags & 0xf0) != 0x10 &&
            (other->flags & 0xf0) != 0x20 && (other->flags & 0xf0) != 0x30 &&
            (other->flags & 0xf0) != 0x40) {
            otherX = other->x.part.whole;
            otherY = other->y.part.whole;
            w = other->frame->w * 2 + 16;
            h = other->frame->h * 2 + 10;
            left = otherX - w / 2;
            top = otherY - h / 2;
            right = w + left;
            bottom = h + top;
            if (x >= left && x <= right && y >= top && y <= bottom) {
                side = 0;
                if (y > otherY) {
                    side |= 1;
                    dir |= 4;
                } else {
                    side |= 4;
                    dir |= 1;
                }
                if (x > otherX) {
                    side |= 2;
                    dir |= 8;
                } else {
                    side |= 8;
                    dir |= 2;
                }
                if ((unit->sides & side) == 0) {
                    return;
                }
                sub_0203e8ec(-0x7ff5, i + 100);
                g_arm9_02170F38[5] = i;
                if ((other->flags & 0xf0) == 0x50) {
                    return;
                }
                sub_02062a64(other, dir);
                return;
            }
        }
    }
}