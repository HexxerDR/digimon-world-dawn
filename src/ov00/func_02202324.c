#include "types.h"

typedef union Fx02202324 {
    s32 w;
    struct {
        u16 lo;
        s16 hi;
    } h;
} Fx02202324;

typedef struct Obj02202324 {
    Fx02202324 x;
    Fx02202324 y;
    u8 pad8[8];
    s32 dx;
    s32 dy;
} Obj02202324;

typedef struct Layer02202324 {
    u16 unk0;
    s16 speedX;
    s16 speedY;
    u16 scroll;
    u8 pad8[4];
} Layer02202324;

typedef struct Map02202324 {
    Layer02202324 layers[3];
} Map02202324;

typedef struct Cam02202324 {
    u32 unk0;
    Fx02202324 x;
    Fx02202324 y;
    u32 unkC;
    Fx02202324 baseX;
    Fx02202324 baseY;
    Fx02202324 layerX[3];
    Fx02202324 layerY[3];
    u8 pad30[0x3C - 0x30];
    Fx02202324 shakeX;
    Fx02202324 shakeY;
    s32 stepX;
    s32 stepY;
    s16 dirX;
    s16 dirY;
} Cam02202324;

typedef struct Lead02202324 {
    Fx02202324 y;
    u32 unk4;
    Fx02202324 x;
} Lead02202324;

extern Cam02202324 D_0218A504;
extern Lead02202324 D_022172D4;
extern Map02202324 *D_0218A86C;
extern Obj02202324 *sub_020623f4(s32);

#define PERCENT_TO_FX_X(v) ((((v) / 100) << 16) - ((((v) % 100) << 16) / 100))
#define PERCENT_TO_FX_Y(v) ((((v) / 100) << 16) + ((((v) % 100) << 16) / 100))

void func_ov00_02202324(void)
{
    Obj02202324 *o = sub_020623f4(2);

    if (o != 0) {
        D_0218A504.shakeX.w -= D_0218A504.stepX;
        D_0218A504.shakeY.w -= D_0218A504.stepY;
        if (D_0218A504.dirX < 0) {
            if (D_0218A504.shakeX.w <= 0) {
                D_0218A504.shakeX.w = 0;
                D_0218A504.stepX = 0;
            }
        } else if (D_0218A504.dirX > 0) {
            if (D_0218A504.shakeX.w >= 0) {
                D_0218A504.shakeX.w = 0;
                D_0218A504.stepX = 0;
            }
        } else {
            D_0218A504.shakeX.w = 0;
            D_0218A504.stepX = 0;
        }
        if (D_0218A504.dirY < 0) {
            if (D_0218A504.shakeY.w <= 0) {
                D_0218A504.shakeY.w = 0;
                D_0218A504.stepY = 0;
            }
        } else if (D_0218A504.dirY > 0) {
            if (D_0218A504.shakeY.w >= 0) {
                D_0218A504.shakeY.w = 0;
                D_0218A504.stepY = 0;
            }
        } else {
            D_0218A504.shakeY.w = 0;
            D_0218A504.stepY = 0;
        }

        D_0218A504.x.h.hi = D_022172D4.x.h.hi + (o->x.h.hi - 0x80 - D_0218A504.shakeX.h.hi);
        D_0218A504.y.h.hi = D_022172D4.y.h.hi + (o->y.h.hi - 0x60 - D_0218A504.shakeY.h.hi);
        if (D_0218A86C->layers[0].scroll == 0) {
            D_0218A504.layerX[0].h.hi = D_022172D4.x.h.hi + (o->x.h.hi - 0x80 - D_0218A504.shakeX.h.hi);
            D_0218A504.layerY[0].h.hi = D_022172D4.y.h.hi + (o->y.h.hi - 0x60 - D_0218A504.shakeY.h.hi);
        } else {
            s32 speedX = D_0218A86C->layers[0].speedX;
            s32 speedY = D_0218A86C->layers[0].speedY;

            D_0218A504.layerX[0].w += PERCENT_TO_FX_X(speedX);
            D_0218A504.layerY[0].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A86C->layers[1].scroll == 0) {
            D_0218A504.layerX[1].h.hi = D_022172D4.x.h.hi + (o->x.h.hi - 0x80 - D_0218A504.shakeX.h.hi);
            D_0218A504.layerY[1].h.hi = D_022172D4.y.h.hi + (o->y.h.hi - 0x60 - D_0218A504.shakeY.h.hi);
        } else {
            s32 speedX = D_0218A86C->layers[1].speedX;
            s32 speedY = D_0218A86C->layers[1].speedY;

            D_0218A504.layerX[1].w += PERCENT_TO_FX_X(speedX);
            D_0218A504.layerY[1].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A86C->layers[2].scroll == 0) {
            D_0218A504.layerX[2].h.hi = D_022172D4.x.h.hi + (o->x.h.hi - 0x80 - D_0218A504.shakeX.h.hi);
            D_0218A504.layerY[2].h.hi = D_022172D4.y.h.hi + (o->y.h.hi - 0x60 - D_0218A504.shakeY.h.hi);
        } else {
            s32 speedX = D_0218A86C->layers[2].speedX;
            s32 speedY = D_0218A86C->layers[2].speedY;

            D_0218A504.layerX[2].w += PERCENT_TO_FX_X(speedX);
            D_0218A504.layerY[2].w += PERCENT_TO_FX_Y(speedY);
        }

        if (o->dx > 0) {
            D_022172D4.x.h.hi++;
        } else if (o->dx < 0) {
            D_022172D4.x.h.hi--;
        }
        if (o->dy > 0) {
            D_022172D4.y.h.hi++;
        } else if (o->dy < 0) {
            D_022172D4.y.h.hi--;
        }
        if (D_022172D4.x.h.hi >= 30) {
            D_022172D4.x.h.hi = 30;
        } else if (D_022172D4.x.h.hi <= -30) {
            D_022172D4.x.h.hi = -30;
        }
        if (D_022172D4.y.h.hi >= 0) {
            D_022172D4.y.h.hi = 0;
        } else if (D_022172D4.y.h.hi <= -15) {
            D_022172D4.y.h.hi = -15;
        }
        D_0218A504.baseX.w = 0;
        D_0218A504.baseY.w = 0;
        D_0218A504.baseX.h.hi = D_0218A504.x.h.hi;
        D_0218A504.baseY.h.hi = D_0218A504.y.h.hi;
    } else {
        D_0218A504.shakeX.w -= D_0218A504.stepX;
        D_0218A504.shakeY.w -= D_0218A504.stepY;
        if (D_0218A504.dirX < 0) {
            if (D_0218A504.shakeX.w <= 0) {
                D_0218A504.shakeX.w = 0;
                D_0218A504.stepX = 0;
            }
        } else if (D_0218A504.dirX > 0) {
            if (D_0218A504.shakeX.w >= 0) {
                D_0218A504.shakeX.w = 0;
                D_0218A504.stepX = 0;
            }
        } else {
            D_0218A504.shakeX.w = 0;
            D_0218A504.stepX = 0;
        }
        if (D_0218A504.dirY < 0) {
            if (D_0218A504.shakeY.w <= 0) {
                D_0218A504.shakeY.w = 0;
                D_0218A504.stepY = 0;
            }
        } else if (D_0218A504.dirY > 0) {
            if (D_0218A504.shakeY.w >= 0) {
                D_0218A504.shakeY.w = 0;
                D_0218A504.stepY = 0;
            }
        } else {
            D_0218A504.shakeY.w = 0;
            D_0218A504.stepY = 0;
        }

        D_0218A504.x.h.hi = D_0218A504.baseX.h.hi - D_0218A504.shakeX.h.hi;
        D_0218A504.y.h.hi = D_0218A504.baseY.h.hi - D_0218A504.shakeY.h.hi;
        if (D_0218A86C->layers[0].scroll == 0) {
            D_0218A504.layerX[0].h.hi = D_0218A504.baseX.h.hi - D_0218A504.shakeX.h.hi;
            D_0218A504.layerY[0].h.hi = D_0218A504.baseY.h.hi - D_0218A504.shakeY.h.hi;
        } else {
            s32 speedX = D_0218A86C->layers[0].speedX;
            s32 speedY = D_0218A86C->layers[0].speedY;

            D_0218A504.layerX[0].w += PERCENT_TO_FX_X(speedX);
            D_0218A504.layerY[0].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A86C->layers[1].scroll == 0) {
            D_0218A504.layerX[1].h.hi = D_0218A504.baseX.h.hi - D_0218A504.shakeX.h.hi;
            D_0218A504.layerY[1].h.hi = D_0218A504.baseY.h.hi - D_0218A504.shakeY.h.hi;
        } else {
            s32 speedX = D_0218A86C->layers[1].speedX;
            s32 speedY = D_0218A86C->layers[1].speedY;

            D_0218A504.layerX[1].w += PERCENT_TO_FX_X(speedX);
            D_0218A504.layerY[1].w += PERCENT_TO_FX_Y(speedY);
        }
        if (D_0218A86C->layers[2].scroll == 0) {
            D_0218A504.layerX[2].h.hi = D_0218A504.baseX.h.hi - D_0218A504.shakeX.h.hi;
            D_0218A504.layerY[2].h.hi = D_0218A504.baseY.h.hi - D_0218A504.shakeY.h.hi;
        } else {
            s32 speedX = D_0218A86C->layers[2].speedX;
            s32 speedY = D_0218A86C->layers[2].speedY;

            D_0218A504.layerX[2].w += PERCENT_TO_FX_X(speedX);
            D_0218A504.layerY[2].w += PERCENT_TO_FX_Y(speedY);
        }
    }
}