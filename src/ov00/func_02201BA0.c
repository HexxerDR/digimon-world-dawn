#include "types.h"

typedef union Fx02201BA0 {
    s32 w;
    struct {
        u16 lo;
        s16 hi;
    } h;
} Fx02201BA0;

typedef struct Obj02201BA0 {
    Fx02201BA0 x;
    Fx02201BA0 y;
    u8 pad8[8];
    s32 dx;
    s32 dy;
} Obj02201BA0;

typedef struct Layer02201BA0 {
    u16 unk0;
    s16 speedX;
    s16 speedY;
    u16 scroll;
    u8 pad8[4];
} Layer02201BA0;

typedef struct Map02201BA0 {
    Layer02201BA0 layers[3];
} Map02201BA0;

typedef struct Cam02201BA0 {
    u32 unk0;
    Fx02201BA0 x;
    Fx02201BA0 y;
    u32 unkC;
    Fx02201BA0 baseX;
    Fx02201BA0 baseY;
    Fx02201BA0 layerX[3];
    Fx02201BA0 layerY[3];
    u8 pad30[0x3C - 0x30];
    Fx02201BA0 shakeX;
    Fx02201BA0 shakeY;
    s32 stepX;
    s32 stepY;
    s16 dirX;
    s16 dirY;
} Cam02201BA0;

typedef struct Lead02201BA0 {
    s32 unk0;
    s16 y;
    s16 unk6;
    s16 x;
    s16 unkA;
} Lead02201BA0;

extern Cam02201BA0 D_0218A4A0;
extern Lead02201BA0 D_022172D4;
extern Map02201BA0 *D_0218A868;
extern Obj02201BA0 *sub_020623a8(s32);

#define PERCENT_TO_FX_X(v) ((((v) / 100) << 16) - ((((v) % 100) << 16) / 100))
#define PERCENT_TO_FX_Y(v) ((((v) / 100) << 16) + ((((v) % 100) << 16) / 100))

void func_ov00_02201BA0(void)
{
    Obj02201BA0 *o = sub_020623a8(2);

    if (o != 0) {
        D_0218A4A0.shakeX.w -= D_0218A4A0.stepX;
        D_0218A4A0.shakeY.w -= D_0218A4A0.stepY;
        if (D_0218A4A0.dirX < 0) {
            if (D_0218A4A0.shakeX.w <= 0) {
                D_0218A4A0.shakeX.w = 0;
                D_0218A4A0.stepX = 0;
            }
        } else if (D_0218A4A0.dirX > 0) {
            if (D_0218A4A0.shakeX.w >= 0) {
                D_0218A4A0.shakeX.w = 0;
                D_0218A4A0.stepX = 0;
            }
        }
        if (D_0218A4A0.dirY < 0) {
            if (D_0218A4A0.shakeY.w <= 0) {
                D_0218A4A0.shakeY.w = 0;
                D_0218A4A0.stepY = 0;
            }
        } else if (D_0218A4A0.dirY > 0) {
            if (D_0218A4A0.shakeY.w >= 0) {
                D_0218A4A0.shakeY.w = 0;
                D_0218A4A0.stepY = 0;
            }
        }

        D_0218A4A0.x.h.hi = D_022172D4.x + (o->x.h.hi - 0x80 - D_0218A4A0.shakeX.h.hi);
        D_0218A4A0.y.h.hi = D_022172D4.y + (o->y.h.hi - 0x60 - D_0218A4A0.shakeY.h.hi);
        if (D_0218A868->layers[0].scroll == 0) {
            D_0218A4A0.layerX[0].h.hi = D_022172D4.x + (o->x.h.hi - 0x80 - D_0218A4A0.shakeX.h.hi);
            D_0218A4A0.layerY[0].h.hi = D_022172D4.y + (o->y.h.hi - 0x60 - D_0218A4A0.shakeY.h.hi);
        } else {
            s32 speedX = D_0218A868->layers[0].speedX;
            s32 speedY = D_0218A868->layers[0].speedY;

            D_0218A4A0.layerX[0].w += PERCENT_TO_FX_X(speedX);
            D_0218A4A0.layerY[0].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A868->layers[1].scroll == 0) {
            D_0218A4A0.layerX[1].h.hi = D_022172D4.x + (o->x.h.hi - 0x80 - D_0218A4A0.shakeX.h.hi);
            D_0218A4A0.layerY[1].h.hi = D_022172D4.y + (o->y.h.hi - 0x60 - D_0218A4A0.shakeY.h.hi);
        } else {
            s32 speedX = D_0218A868->layers[1].speedX;
            s32 speedY = D_0218A868->layers[1].speedY;

            D_0218A4A0.layerX[1].w += PERCENT_TO_FX_X(speedX);
            D_0218A4A0.layerY[1].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A868->layers[2].scroll == 0) {
            D_0218A4A0.layerX[2].h.hi = D_022172D4.x + (o->x.h.hi - 0x80 - D_0218A4A0.shakeX.h.hi);
            D_0218A4A0.layerY[2].h.hi = D_022172D4.y + (o->y.h.hi - 0x60 - D_0218A4A0.shakeY.h.hi);
        } else {
            s32 speedX = D_0218A868->layers[2].speedX;
            s32 speedY = D_0218A868->layers[2].speedY;

            D_0218A4A0.layerX[2].w += PERCENT_TO_FX_X(speedX);
            D_0218A4A0.layerY[2].w += PERCENT_TO_FX_Y(speedY);
        }

        if (o->dx > 0) {
            D_022172D4.x++;
        } else if (o->dx < 0) {
            D_022172D4.x--;
        }
        if (o->dy > 0) {
            D_022172D4.y++;
        } else if (o->dy < 0) {
            D_022172D4.y--;
        }
        if (D_022172D4.x >= 30) {
            D_022172D4.x = 30;
        } else if (D_022172D4.x <= -30) {
            D_022172D4.x = -30;
        }
        if (D_022172D4.y >= 0) {
            D_022172D4.y = 0;
        } else if (D_022172D4.y <= -15) {
            D_022172D4.y = -15;
        }
        D_0218A4A0.baseX.w = 0;
        D_0218A4A0.baseY.w = 0;
        D_0218A4A0.baseX.h.hi = D_0218A4A0.x.h.hi;
        D_0218A4A0.baseY.h.hi = D_0218A4A0.y.h.hi;
    } else {
        D_0218A4A0.shakeX.w -= D_0218A4A0.stepX;
        D_0218A4A0.shakeY.w -= D_0218A4A0.stepY;
        if (D_0218A4A0.dirX < 0) {
            if (D_0218A4A0.shakeX.w <= 0) {
                D_0218A4A0.shakeX.w = 0;
                D_0218A4A0.stepX = 0;
            }
        } else if (D_0218A4A0.dirX > 0) {
            if (D_0218A4A0.shakeX.w >= 0) {
                D_0218A4A0.shakeX.w = 0;
                D_0218A4A0.stepX = 0;
            }
        } else {
            D_0218A4A0.shakeX.w = 0;
            D_0218A4A0.stepX = 0;
        }
        if (D_0218A4A0.dirY < 0) {
            if (D_0218A4A0.shakeY.w <= 0) {
                D_0218A4A0.shakeY.w = 0;
                D_0218A4A0.stepY = 0;
            }
        } else if (D_0218A4A0.dirY > 0) {
            if (D_0218A4A0.shakeY.w >= 0) {
                D_0218A4A0.shakeY.w = 0;
                D_0218A4A0.stepY = 0;
            }
        } else {
            D_0218A4A0.shakeY.w = 0;
            D_0218A4A0.stepY = 0;
        }

        D_0218A4A0.x.h.hi = D_0218A4A0.baseX.h.hi - D_0218A4A0.shakeX.h.hi;
        D_0218A4A0.y.h.hi = D_0218A4A0.baseY.h.hi - D_0218A4A0.shakeY.h.hi;
        if (D_0218A868->layers[0].scroll == 0) {
            D_0218A4A0.layerX[0].h.hi = D_0218A4A0.baseX.h.hi - D_0218A4A0.shakeX.h.hi;
            D_0218A4A0.layerY[0].h.hi = D_0218A4A0.baseY.h.hi - D_0218A4A0.shakeY.h.hi;
        } else {
            s32 speedX = D_0218A868->layers[0].speedX;
            s32 speedY = D_0218A868->layers[0].speedY;

            D_0218A4A0.layerX[0].w += PERCENT_TO_FX_X(speedX);
            D_0218A4A0.layerY[0].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A868->layers[1].scroll == 0) {
            D_0218A4A0.layerX[1].h.hi = D_0218A4A0.baseX.h.hi - D_0218A4A0.shakeX.h.hi;
            D_0218A4A0.layerY[1].h.hi = D_0218A4A0.baseY.h.hi - D_0218A4A0.shakeY.h.hi;
        } else {
            s32 speedX = D_0218A868->layers[1].speedX;
            s32 speedY = D_0218A868->layers[1].speedY;

            D_0218A4A0.layerX[1].w += PERCENT_TO_FX_X(speedX);
            D_0218A4A0.layerY[1].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A868->layers[2].scroll == 0) {
            D_0218A4A0.layerX[2].h.hi = D_0218A4A0.baseX.h.hi - D_0218A4A0.shakeX.h.hi;
            D_0218A4A0.layerY[2].h.hi = D_0218A4A0.baseY.h.hi - D_0218A4A0.shakeY.h.hi;
        } else {
            s32 speedX = D_0218A868->layers[2].speedX;
            s32 speedY = D_0218A868->layers[2].speedY;

            D_0218A4A0.layerX[2].w += PERCENT_TO_FX_X(speedX);
            D_0218A4A0.layerY[2].w += PERCENT_TO_FX_Y(speedY);
        }
    }
}