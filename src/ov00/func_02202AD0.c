#include "types.h"

typedef union Fx02202AD0 {
    s32 w;
    struct {
        u16 lo;
        s16 hi;
    } h;
} Fx02202AD0;

typedef struct Layer02202AD0 {
    u16 unk0;
    s16 speedX;
    s16 speedY;
    u16 scroll;
    u8 pad8[4];
} Layer02202AD0;

typedef struct Map02202AD0 {
    Layer02202AD0 layers[3];
} Map02202AD0;

typedef struct Cam02202AD0 {
    u32 unk0;
    Fx02202AD0 x;           /* 0x04 */
    Fx02202AD0 y;           /* 0x08 */
    u16 w;                  /* 0x0C: tiles */
    u16 h;                  /* 0x0E */
    Fx02202AD0 baseX;
    Fx02202AD0 baseY;
    Fx02202AD0 layerX[3];   /* 0x18 */
    Fx02202AD0 layerY[3];   /* 0x24 */
    u16 layerW[3];          /* 0x30 */
    u16 layerH[3];          /* 0x36 */
} Cam02202AD0;

typedef struct Load02202AD0 {
    s32 unk0;
    void *src;              /* 0x04 */
    s32 dst;                /* 0x08 */
    s32 unkC;
    s32 unk10;
    u16 size;               /* 0x14 */
} Load02202AD0;

extern Cam02202AD0 D_0218A4A0;
extern Map02202AD0 *D_0218A868;
extern u8 *D_022172D4[];
extern u16 D_0218CA0C[2][0x800]; /* 0x1000 bytes uploaded per map */


void *sub_0208245c(void);
void sub_02201ba0(void);
void sub_0207ec20(void *src, void *dst, s32 x, s32 y, s32 w, s32 h);
s32 sub_020026c0(void);
s32 sub_020025b4(void);
void sub_02049f5c(Load02202AD0 *load);
void sub_0204b62c(s32 bg, s32 x, s32 y);

void func_ov00_02202AD0(void)
{
    Load02202AD0 load;
    s16 *x0;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    s16 *x2;
    s16 *y2;
    s16 *x;
    s16 *y;

    sub_0208245c();
    __clear(&load, sizeof(load));
    if (D_0218A868 == 0) {
        return;
    }
    sub_02201ba0();

    x0 = &D_0218A4A0.layerX[0].h.hi;
    y0 = &D_0218A4A0.layerY[0].h.hi;
    x1 = &D_0218A4A0.layerX[1].h.hi;
    y1 = &D_0218A4A0.layerY[1].h.hi;
    x2 = &D_0218A4A0.layerX[2].h.hi;
    y2 = &D_0218A4A0.layerY[2].h.hi;
    x = &D_0218A4A0.x.h.hi;
    y = &D_0218A4A0.y.h.hi;

    if (*x < 0) {
        *x = 0;
    }
    if (*y < 0) {
        *y = 0;
    }
    if (*x > D_0218A4A0.w * 8 - 0x100) {
        *x = D_0218A4A0.w * 8 - 0x100;
    }
    if (*y > D_0218A4A0.h * 8 - 0xc0) {
        *y = D_0218A4A0.h * 8 - 0xc0;
    }
    if (D_0218A868->layers[0].scroll != 0) {
        if (*x0 < 0) {
            *x0 = D_0218A4A0.layerW[0] * 8;
        }
        if (*y0 < 0) {
            *y0 = D_0218A4A0.layerH[0] * 8;
        }
        if (*x0 > D_0218A4A0.layerW[0] * 8) {
            *x0 = 0;
        }
        if (*y0 > D_0218A4A0.layerH[0] * 8) {
            *y0 = 0;
        }
    } else {
        if (*x0 < 0) {
            *x0 = 0;
        }
        if (*y0 < 0) {
            *y0 = 0;
        }
        if (*x0 > D_0218A4A0.layerW[0] * 8 - 0x100) {
            *x0 = D_0218A4A0.layerW[0] * 8 - 0x100;
        }
        if (*y0 > D_0218A4A0.layerH[0] * 8 - 0xc0) {
            *y0 = D_0218A4A0.layerH[0] * 8 - 0xc0;
        }
    }
    if (D_0218A868->layers[1].scroll != 0) {
        if (*x1 < 0) {
            *x1 = D_0218A4A0.layerW[1] * 8;
        }
        if (*y1 < 0) {
            *y1 = D_0218A4A0.layerH[1] * 8;
        }
        if (*x1 > D_0218A4A0.layerW[1] * 8) {
            *x1 = 0;
        }
        if (*y1 > D_0218A4A0.layerH[1] * 8) {
            *y1 = 0;
        }
    } else {
        if (*x1 < 0) {
            *x1 = 0;
        }
        if (*y1 < 0) {
            *y1 = 0;
        }
        if (*x1 > D_0218A4A0.layerW[1] * 8 - 0x100) {
            *x1 = D_0218A4A0.layerW[1] * 8 - 0x100;
        }
        if (*y1 > D_0218A4A0.layerH[1] * 8 - 0xc0) {
            *y1 = D_0218A4A0.layerH[1] * 8 - 0xc0;
        }
    }
    if (D_0218A868->layers[2].scroll != 0) {
        if (*x2 < 0) {
            *x2 = D_0218A4A0.layerW[2] * 8;
        }
        if (*y2 < 0) {
            *y2 = D_0218A4A0.layerH[2] * 8;
        }
        if (*x2 > D_0218A4A0.layerW[2] * 8) {
            *x2 = 0;
        }
        if (*y2 > D_0218A4A0.layerH[2] * 8) {
            *y2 = 0;
        }
    } else {
        if (*x2 < 0) {
            *x2 = 0;
        }
        if (*y2 < 0) {
            *y2 = 0;
        }
        if (*x2 > D_0218A4A0.layerW[2] * 8 - 0x100) {
            *x2 = D_0218A4A0.layerW[2] * 8 - 0x100;
        }
        if (*y2 > D_0218A4A0.layerH[2] * 8 - 0xc0) {
            *y2 = D_0218A4A0.layerH[2] * 8 - 0xc0;
        }
    }
    if (D_022172D4[3] != 0) {
        sub_0207ec20(D_022172D4[3] + 4, D_0218CA0C[0], D_0218A4A0.layerX[0].h.hi >> 3, D_0218A4A0.layerY[0].h.hi >> 3, D_0218A4A0.layerW[0], D_0218A4A0.layerH[0]);
        load.src = D_0218CA0C[0];
        load.dst = sub_020026c0();
        load.size = 0x1000;
        sub_02049f5c(&load);
        sub_0204b62c(2, D_0218A4A0.layerX[0].h.hi & 7, D_0218A4A0.layerY[0].h.hi & 7);
    }
    if (D_022172D4[7] != 0) {
        sub_0207ec20(D_022172D4[7] + 4, D_0218CA0C[1], D_0218A4A0.layerX[1].h.hi >> 3, D_0218A4A0.layerY[1].h.hi >> 3, D_0218A4A0.layerW[1], D_0218A4A0.layerH[1]);
        load.src = D_0218CA0C[1];
        load.dst = sub_020025b4();
        load.size = 0x1000;
        sub_02049f5c(&load);
        sub_0204b62c(3, D_0218A4A0.layerX[1].h.hi & 7, D_0218A4A0.layerY[1].h.hi & 7);
    }
}
