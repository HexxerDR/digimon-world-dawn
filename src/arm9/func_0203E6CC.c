#include "types.h"

typedef struct {
    u16 a;
    u16 idx;
    u8 b4;
    u8 b5[16];
    u8 pad15[3];
    s32 w18;
    u16 h1c;
    u16 h1e;
    u16 h20;
    u16 h22;
    s16 h24;
    u8 pad26[0x36];
    u16 h5c[8];
    u8 b6c[4];
    u16 h70;
    u16 h72;
    u16 h74;
    u16 h76;
    u8 pad78[0x10];
} Ent;

extern Ent data_0214B208[];

u8 func_arm9_0203E6CC(s32 w, s32 i)
{
    Ent *e;
    s32 k;

    for (; i < 0x20; i++) {
        if (data_0214B208[i].a == 0) break;
    }
    data_0214B208[i].a = 1;
    e = &data_0214B208[i];
    e->idx = i;
    e->w18 = w;
    e->h1c = 0;
    e->h1e = 0;
    e->h20 = 0xffff;
    e->h22 = 0xffff;
    e->b4 = 0xff;
    for (k = 0; k < 16; k++) e->b5[k] = 0xff;
    e->h70 = 0xffff;
    e->h72 = 0xffff;
    e->h74 = 0xffff;
    e->h76 = 0xffff;
    e->h24 = -1;
    for (k = 0; k < 8; k++) e->h5c[k] = 0;
    for (k = 0; k < 4; k++) e->b6c[k] = 0;
    return i;
}
