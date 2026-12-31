#include "types.h"

/* 16.16 coordinate whose whole part is also used on its own */
typedef union Fix020649E8 {
    s32 fx;
    struct {
        u16 frac;
        s16 px;
    } i;
} Fix020649E8;

typedef struct Actor020649E8 {
    Fix020649E8 x;      /* 0x00 */
    Fix020649E8 y;      /* 0x04 */
    u8 pad8[8];
    s32 velX;           /* 0x10 */
    s32 velY;           /* 0x14 */
    u8 pad18[4];
    s16 speed;          /* 0x1C */
    u8 pad1E[6];
    u32 flags;          /* 0x24 */
    u8 pad28[0x52];
    s16 dir;            /* 0x7A */
} Actor020649E8;

/* last 80 steps of the leader, read by the followers */
typedef struct Trail020649E8 {
    s32 x[80];          /* 0x000 */
    s32 y[80];          /* 0x140 */
    u16 dir[80];        /* 0x280 */
    u16 lag1;           /* 0x320 */
    u16 lag2;           /* 0x322 */
    u16 lag3;           /* 0x324 */
    u16 lag;            /* 0x326 */
    s32 steps;          /* 0x328 */
} Trail020649E8;

typedef struct Walk020649E8 {
    Actor020649E8 *actor; /* 0x00 */
    Trail020649E8 *trail; /* 0x04 */
    u8 pad8[4];
    s16 goalX;          /* 0x0C */
    s16 goalY;          /* 0x0E */
    s32 stepX;          /* 0x10 */
    s32 stepY;          /* 0x14 */
    s16 signX;          /* 0x18 */
    s16 signY;          /* 0x1A */
    u8 pad1C[4];
    u8 mode;            /* 0x20 */
    s8 speed;           /* 0x21 */
} Walk020649E8;

/* Moves the actor toward the goal; bit 0 = y reached, bit 1 = x reached. */
u8 func_arm9_020649E8(Walk020649E8 *walk)
{
    u8 reached = 0;
    Actor020649E8 *actor = walk->actor;
    Fix020649E8 dx;
    Fix020649E8 dy;
    s32 velX;
    s32 velY;
    s32 i;

    actor->speed = walk->speed;
    switch (walk->mode) {
    case 0:
        actor->velX = 0;
        actor->velY = 0;
        if (walk->goalY < actor->y.i.px) {
            if (walk->goalX < actor->x.i.px) {
                actor->velX -= walk->speed << 16;
                actor->velY -= walk->speed << 15;
            } else if (walk->goalX > actor->x.i.px) {
                actor->velX += walk->speed << 16;
                actor->velY -= walk->speed << 15;
            } else {
                actor->velX = 0;
                actor->velY -= walk->speed << 16;
            }
        } else if (walk->goalY > actor->y.i.px) {
            if (walk->goalX < actor->x.i.px) {
                actor->velX -= walk->speed << 16;
                actor->velY += walk->speed << 15;
            } else if (walk->goalX > actor->x.i.px) {
                actor->velX += actor->speed << 16;
                actor->velY += walk->speed << 15;
            } else {
                actor->velX = 0;
                actor->velY += walk->speed << 16;
            }
        } else {
            if (walk->goalX < actor->x.i.px) {
                actor->velX -= walk->speed << 16;
                actor->velY = 0;
            } else if (walk->goalX > actor->x.i.px) {
                actor->velX += walk->speed << 16;
                actor->velY = 0;
            } else {
                actor->velX = 0;
                actor->velY = 0;
            }
        }
        break;
    case 1:
        actor->velX = walk->stepX * walk->speed;
        actor->velY = walk->stepY * walk->speed;
        break;
    }

    if (walk->speed == -1) {
        actor->x.i.px = walk->goalX;
        actor->y.i.px = walk->goalY;
    }

    if (walk->signY == -1) {
        if (walk->signX == -1) {
            if (actor->y.i.px <= walk->goalY) {
                actor->y.i.px = walk->goalY;
                reached |= 1;
            }
            if (actor->x.i.px <= walk->goalX) {
                actor->x.i.px = walk->goalX;
                reached |= 2;
            }
        } else if (walk->signX == 1) {
            if (actor->y.i.px <= walk->goalY) {
                actor->y.i.px = walk->goalY;
                reached |= 1;
            }
            if (actor->x.i.px >= walk->goalX) {
                actor->x.i.px = walk->goalX;
                reached |= 2;
            }
        } else if (actor->y.i.px <= walk->goalY) {
            actor->y.i.px = walk->goalY;
            actor->x.i.px = walk->goalX;
            reached |= 3;
        }
    } else if (walk->signY == 1) {
        if (walk->signX == -1) {
            if (actor->y.i.px >= walk->goalY) {
                actor->y.i.px = walk->goalY;
                reached |= 1;
            }
            if (actor->x.i.px <= walk->goalX) {
                actor->x.i.px = walk->goalX;
                reached |= 2;
            }
        } else if (walk->signX == 1) {
            if (actor->y.i.px >= walk->goalY) {
                actor->y.i.px = walk->goalY;
                reached |= 1;
            }
            if (actor->x.i.px >= walk->goalX) {
                actor->x.i.px = walk->goalX;
                reached |= 2;
            }
        } else if (actor->y.i.px >= walk->goalY) {
            actor->y.i.px = walk->goalY;
            actor->x.i.px = walk->goalX;
            reached |= 3;
        }
    } else {
        if (walk->signX == -1) {
            if (actor->x.i.px <= walk->goalX) {
                actor->y.i.px = walk->goalY;
                actor->x.i.px = walk->goalX;
                reached |= 3;
            }
        } else if (walk->signX == 1) {
            if (actor->x.i.px >= walk->goalX) {
                actor->y.i.px = walk->goalY;
                actor->x.i.px = walk->goalX;
                reached |= 3;
            }
        } else {
            actor->y.i.px = walk->goalY;
            actor->x.i.px = walk->goalX;
            reached |= 3;
        }
    }

    if (reached == 3) {
        actor->velX = 0;
        actor->velY = 0;
    }

    if ((actor->flags & 0xf0) != 0x10) {
        return reached;
    }
    if (actor->speed == 1) {
        if (walk->trail->lag < 20) {
            walk->trail->lag++;
        } else {
            walk->trail->lag = 20;
        }
    } else if (actor->speed == 2) {
        if (walk->trail->lag < 10) {
            walk->trail->lag++;
        } else {
            walk->trail->lag = 10;
        }
    }

    dx.fx = actor->x.fx - walk->trail->x[0];
    if (dx.fx < 0) {
        dx.fx *= -1;
    }
    dy.fx = actor->y.fx - walk->trail->y[0];
    if (dy.fx < 0) {
        dy.fx *= -1;
    }
    velX = actor->velX;
    if (velX < 0) {
        velX *= -1;
    }
    velY = actor->velY;
    if (velY < 0) {
        velY *= -1;
    }

    if ((dx.i.px != 0 || dy.i.px != 0) && (velX != 0 || velY != 0)) {
        walk->trail->steps++;
        if (walk->trail->lag > walk->trail->lag1) {
            walk->trail->lag1++;
        } else if (walk->trail->lag < walk->trail->lag1) {
            walk->trail->lag1--;
        }
        if (walk->trail->lag2 < walk->trail->lag * 2) {
            walk->trail->lag2++;
        } else if (walk->trail->lag * 2 < walk->trail->lag2) {
            walk->trail->lag2--;
        }
        if (walk->trail->lag * 3 > walk->trail->lag3) {
            walk->trail->lag3++;
        } else if (walk->trail->lag * 3 < walk->trail->lag3) {
            walk->trail->lag3--;
        }
        for (i = 79; i > 0; i--) {
            walk->trail->x[i] = walk->trail->x[i - 1];
            walk->trail->y[i] = walk->trail->y[i - 1];
            walk->trail->dir[i] = walk->trail->dir[i - 1];
        }
        walk->trail->x[0] = actor->x.fx;
        walk->trail->y[0] = actor->y.fx;
        walk->trail->dir[0] = actor->dir;
    }

    return reached;
}