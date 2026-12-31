#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[8];
    s32 w10;
    s32 w14;
} Q0207AFAC;

typedef struct {
    s16 h0;
    u8 pad2[2];
    s32 w4[8];
    Q0207AFAC *p24[8];
    u16 h44[8];
    u8 pad54[0x28];
    u8 b7c[8];
} S0207AFAC;

typedef struct {
    u32 w0;
    s32 w4;
    s32 w8;
    u32 wc;
    u32 w10;
    s16 h14;
    s16 h16;
} Blk0207AFAC;

extern S0207AFAC *sub_0207b154_r(s32);
extern void sub_02049f5c_r(Blk0207AFAC *);

void func_arm9_0207AFAC(void)
{
    Blk0207AFAC blk = {0, 0, 0, 0, 0, 0, 0};
    s32 i;
    s32 j;
    S0207AFAC *p;

    for (i = 0; i < 0x40; i++) {
        p = sub_0207b154_r((s16)i);
        for (j = 0; j < 8; j++) {
            if (p->b7c[j] != 0) {
                blk.w4 = p->p24[j]->w14;
                blk.w8 = (p->h44[j] << 7) + 0x6400000;
                blk.h14 = p->p24[j]->w10;
                sub_02049f5c_r(&blk);
                p->b7c[j] = 0;
            }
        }
    }
}
