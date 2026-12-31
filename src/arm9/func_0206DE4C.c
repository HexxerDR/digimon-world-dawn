#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u16 ha;
    s32 w0c;
    u16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    u16 h18;
    u16 h1a;
} S_0206DE4C;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u16 ha;
    s32 w0c;
    u8 pad10[4];
    u16 h14;
    s16 h16;
    s16 h18;
    s16 h1a;
    u16 h1c;
    u16 h1e;
    u16 h20;
    u8 pad22[0x9c - 0x22];
} E_0206DE4C;

extern E_0206DE4C g_arm9_cb_0217ED74[];

void func_arm9_0206DE4C(s16 idx, S_0206DE4C *s)
{
    E_0206DE4C *e = &g_arm9_cb_0217ED74[idx];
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
    e->w0c = s->w0c;
    func_arm9_02032E70(e->ha);
    e->h14 = s->h10;
    e->h16 = s->h12;
    e->h18 = s->h14;
    e->h1a = s->h16;
    e->h1c = s->h18;
    e->h1e = s->h1a;
    e->h20 = 0xae;
    sub_0201A154((u8 *)e + 0x24, 0, 0x28);
    sub_0201A154((u8 *)e + 0x4c, 0, 0x28);
    sub_0201A154((u8 *)e + 0x74, 0, 0x28);
}
