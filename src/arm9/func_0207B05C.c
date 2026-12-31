#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[8];
    s32 w10;
    s32 w14;
} Q0207B05C;

typedef struct {
    s16 h0;
    u8 pad2[2];
    s32 w4[8];
    Q0207B05C *p24[8];
    u8 pad44[0x10];
    u16 h54[8];
    u8 pad64[0x20];
    u8 b84[8];
} S0207B05C;

typedef struct {
    u32 w0;
    s32 w4;
    s32 w8;
    u32 wc;
    u32 w10;
    s16 h14;
    s16 h16;
} Blk0207B05C;

extern S0207B05C *sub_0207b154_r(s32);
extern void sub_02049f5c_r(Blk0207B05C *);

void func_arm9_0207B05C(void)
{
    Blk0207B05C blk = {0, 0, 0, 0, 0, 0, 0};
    s32 i;
    s32 j;
    S0207B05C *p;

    for (i = 0; i < 0x40; i++) {
        p = sub_0207b154_r((s16)i);
        for (j = 0; j < 8; j++) {
            if (p->b84[j] != 0) {
                blk.w4 = p->p24[j]->w14;
                blk.w8 = (p->h54[j] << 7) + 0x6600000;
                blk.h14 = p->p24[j]->w10;
                sub_02049f5c_r(&blk);
                p->b84[j] = 0;
            }
        }
    }
}

