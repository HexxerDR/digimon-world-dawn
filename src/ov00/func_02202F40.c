#include "types.h"

typedef union Fx02202F40 {
    s32 w;
    struct {
        u16 lo;
        s16 hi;
    } h;
} Fx02202F40;

typedef struct Layer02202F40 {
    u16 unk0;
    s16 speedX;
    s16 speedY;
    u16 scroll;
    u8 pad8[4];
} Layer02202F40;

typedef struct Map02202F40 {
    Layer02202F40 layers[3];
} Map02202F40;

typedef struct Cam02202F40 {
    u32 unk0;
    Fx02202F40 x;           /* 0x04 */
    Fx02202F40 y;           /* 0x08 */
    u16 w;                  /* 0x0C: tiles */
    u16 h;                  /* 0x0E */
    Fx02202F40 baseX;
    Fx02202F40 baseY;
    Fx02202F40 layerX[3];   /* 0x18 */
    Fx02202F40 layerY[3];   /* 0x24 */
    u16 layerW[3];          /* 0x30 */
    u16 layerH[3];          /* 0x36 */
} Cam02202F40;

typedef struct Load02202F40 {
    s32 unk0;
    void *src;              /* 0x04 */
    s32 dst;                /* 0x08 */
    s32 unkC;
    s32 unk10;
    u16 size;               /* 0x14 */
} Load02202F40;

extern Cam02202F40 D_0218A504;
extern Map02202F40 *D_0218A86C;
extern u8 *D_022172D4[];
extern u16 D_0218AA0C[2][0x800]; /* 0x1000 bytes uploaded per map */


void *sub_0208245c(void);
void sub_02202324(void);
void sub_0207ec20(void *src, void *dst, s32 x, s32 y, s32 w, s32 h);
s32 sub_02002640(void);
s32 sub_02002534(void);
void sub_02049f5c(Load02202F40 *load);
void sub_0204b64c(s32 bg, s32 x, s32 y);

void func_ov00_02202F40(void)
{
    Load02202F40 load;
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
    if (D_0218A86C == 0) {
        return;
    }
    sub_02202324();

    x0 = &D_0218A504.layerX[0].h.hi;
    y0 = &D_0218A504.layerY[0].h.hi;
    x1 = &D_0218A504.layerX[1].h.hi;
    y1 = &D_0218A504.layerY[1].h.hi;
    x2 = &D_0218A504.layerX[2].h.hi;
    y2 = &D_0218A504.layerY[2].h.hi;
    x = &D_0218A504.x.h.hi;
    y = &D_0218A504.y.h.hi;

    if (*x < 0) {
        *x = 0;
    }
    if (*y < 0) {
        *y = 0;
    }
    if (*x > D_0218A504.w * 8 - 0x100) {
        *x = D_0218A504.w * 8 - 0x100;
    }
    if (*y > D_0218A504.h * 8 - 0xc0) {
        *y = D_0218A504.h * 8 - 0xc0;
    }
    if (D_0218A86C->layers[0].scroll != 0) {
        if (*x0 < 0) {
            *x0 = D_0218A504.layerW[0] * 8;
        }
        if (*y0 < 0) {
            *y0 = D_0218A504.layerH[0] * 8;
        }
        if (*x0 > D_0218A504.layerW[0] * 8) {
            *x0 = 0;
        }
        if (*y0 > D_0218A504.layerH[0] * 8) {
            *y0 = 0;
        }
    } else {
        if (*x0 < 0) {
            *x0 = 0;
        }
        if (*y0 < 0) {
            *y0 = 0;
        }
        if (*x0 > D_0218A504.layerW[0] * 8 - 0x100) {
            *x0 = D_0218A504.layerW[0] * 8 - 0x100;
        }
        if (*y0 > D_0218A504.layerH[0] * 8 - 0xc0) {
            *y0 = D_0218A504.layerH[0] * 8 - 0xc0;
        }
    }
    if (D_0218A86C->layers[1].scroll != 0) {
        if (*x1 < 0) {
            *x1 = D_0218A504.layerW[1] * 8;
        }
        if (*y1 < 0) {
            *y1 = D_0218A504.layerH[1] * 8;
        }
        if (*x1 > D_0218A504.layerW[1] * 8) {
            *x1 = 0;
        }
        if (*y1 > D_0218A504.layerH[1] * 8) {
            *y1 = 0;
        }
    } else {
        if (*x1 < 0) {
            *x1 = 0;
        }
        if (*y1 < 0) {
            *y1 = 0;
        }
        if (*x1 > D_0218A504.layerW[1] * 8 - 0x100) {
            *x1 = D_0218A504.layerW[1] * 8 - 0x100;
        }
        if (*y1 > D_0218A504.layerH[1] * 8 - 0xc0) {
            *y1 = D_0218A504.layerH[1] * 8 - 0xc0;
        }
    }
    if (D_0218A86C->layers[2].scroll != 0) {
        if (*x2 < 0) {
            *x2 = D_0218A504.layerW[2] * 8;
        }
        if (*y2 < 0) {
            *y2 = D_0218A504.layerH[2] * 8;
        }
        if (*x2 > D_0218A504.layerW[2] * 8) {
            *x2 = 0;
        }
        if (*y2 > D_0218A504.layerH[2] * 8) {
            *y2 = 0;
        }
    } else {
        if (*x2 < 0) {
            *x2 = 0;
        }
        if (*y2 < 0) {
            *y2 = 0;
        }
        if (*x2 > D_0218A504.layerW[2] * 8 - 0x100) {
            *x2 = D_0218A504.layerW[2] * 8 - 0x100;
        }
        if (*y2 > D_0218A504.layerH[2] * 8 - 0xc0) {
            *y2 = D_0218A504.layerH[2] * 8 - 0xc0;
        }
    }
    if (D_022172D4[8] != 0) {
        sub_0207ec20(D_022172D4[8] + 4, D_0218AA0C[0], D_0218A504.layerX[0].h.hi >> 3, D_0218A504.layerY[0].h.hi >> 3, D_0218A504.layerW[0], D_0218A504.layerH[0]);
        load.src = D_0218AA0C[0];
        load.dst = sub_02002640();
        load.size = 0x1000;
        sub_02049f5c(&load);
        sub_0204b64c(2, D_0218A504.layerX[0].h.hi & 7, D_0218A504.layerY[0].h.hi & 7);
    }
    if (D_022172D4[13] != 0) {
        sub_0207ec20(D_022172D4[13] + 4, D_0218AA0C[1], D_0218A504.layerX[1].h.hi >> 3, D_0218A504.layerY[1].h.hi >> 3, D_0218A504.layerW[1], D_0218A504.layerH[1]);
        load.src = D_0218AA0C[1];
        load.dst = sub_02002534();
        load.size = 0x1000;
        sub_02049f5c(&load);
        sub_0204b64c(3, D_0218A504.layerX[1].h.hi & 7, D_0218A504.layerY[1].h.hi & 7);
    }
}
