#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    u16 h12;
    u16 h14;
    s16 h16;
    u8 pad18[0xa0];
} E0206AF00;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    u16 h12;
    u16 h14;
} S0206AF00;

extern E0206AF00 g_arm9_0217F0E8[];

void func_arm9_0206AF00(s16 idx, S0206AF00 *s)
{
    E0206AF00 *e = &g_arm9_0217F0E8[idx];

    if ((e->b1 & 1) != 0) {
        return;
    }
    e->b0 = s->b0;
    e->b1 = 3;
    e->h2 = s->h2;
    e->h4 = s->h4;
    e->h6 = s->h6;
    e->h8 = s->h8;
    e->ha = s->ha;
    e->hc = s->hc;
    e->he = s->he;
    e->h10 = s->h10;
    e->h12 = s->h12;
    e->h14 = s->h14;
    e->h16 = 0x32;
    sub_0201A154((u8 *)e + 0x18, 0, 0x28);
    sub_0201A154((u8 *)e + 0x40, 0, 0x28);
    sub_0201A154((u8 *)e + 0x68, 0, 0x28);
    sub_0201A154((u8 *)e + 0x90, 0, 0x28);
}
