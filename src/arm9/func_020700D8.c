#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u16 ha;
    s32 wc;
    u16 h10;
    u16 pad12;
    s32 w14;
    u16 h18;
    u16 pad1a;
    s32 w1c;
    u16 h20;
    s16 h22;
    s16 h24;
    u16 h26;
    u16 h28;
    u16 h2a;
    u8 b2c[0x28];
    u8 b54[0x28];
} Rec020700D8;

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u16 ha;
    u16 hc;
    u16 he;
    u16 h10;
    s16 h12;
    s16 h14;
    u16 h16;
    u16 h18;
} In020700D8;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} T020700D8;

extern Rec020700D8 g_arm9_0217EBE0[];
extern s32 sub_02032d88(u16);
extern void sub_0201A154(u8 *, s32, s32);
extern T020700D8 *sub_0204fbdc(u8);
extern u16 sub_0207aaa8(u16, s32, s32, u16, u16);
extern u16 sub_0207a944(s32, s32, s32, u16, u16);

void func_arm9_020700D8(s16 idx, In020700D8 *in)
{
    Rec020700D8 *rec;
    T020700D8 *t;

    rec = &g_arm9_0217EBE0[idx];
    if (rec->b1 & 1) {
        return;
    }
    if (sub_02032d88(in->ha) == 0) {
        return;
    }
    rec->ha = in->ha;
    rec->b0 = in->b0;
    rec->b1 = 3;
    rec->h2 = in->h2;
    rec->h4 = in->h4;
    rec->h6 = in->h6;
    rec->h8 = in->h8;
    rec->h10 = in->hc;
    rec->h18 = in->he;
    rec->h20 = in->h10;
    rec->h22 = in->h12;
    rec->h24 = in->h14;
    rec->h26 = in->h16;
    rec->h28 = in->h18;
    rec->h2a = 0x7e;
    sub_0201A154(rec->b2c, 0, 0x28);
    sub_0201A154(rec->b54, 0, 0x28);
    if (rec->b0 != 0xff) {
        t = sub_0204fbdc(rec->b0);
        if (rec->h28 & 1) {
            rec->wc = sub_0207aaa8(0x18b, (t->he + rec->h2) * 8, (t->h10 + (rec->h4 - 1)) * 8, rec->h10, 0);
            rec->w14 = sub_0207aaa8(0x201, (t->he + rec->h2) * 8, (t->h10 + (rec->h4 - 6)) * 8, rec->h18, 0);
            rec->w1c = sub_0207aaa8(0x1f2, (t->he + (rec->h2 + 4)) * 8, (t->h10 + (rec->h4 - 3)) * 8, rec->h20, 0);
            return;
        }
        rec->wc = sub_0207a944(0x18b, (t->he + rec->h2) * 8, (t->h10 + (rec->h4 - 1)) * 8, rec->h10, 0);
        rec->w14 = sub_0207a944(0x201, (t->he + rec->h2) * 8, (t->h10 + (rec->h4 - 6)) * 8, rec->h18, 0);
        rec->w1c = sub_0207a944(0x1f2, (t->he + (rec->h2 + 4)) * 8, (t->h10 + (rec->h4 - 3)) * 8, rec->h20, 0);
        return;
    }
    if (rec->h28 & 1) {
        rec->wc = sub_0207aaa8(0x18b, rec->h2 << 3, (rec->h4 - 1) * 8, rec->h10, 0);
        rec->w14 = sub_0207aaa8(0x201, rec->h2 << 3, (rec->h4 - 6) * 8, rec->h18, 0);
        rec->w1c = sub_0207aaa8(0x1f2, (rec->h2 + 4) * 8, (rec->h4 - 3) * 8, rec->h20, 0);
        return;
    }
    rec->wc = sub_0207a944(0x18b, rec->h2 << 3, (rec->h4 - 1) * 8, rec->h10, 0);
    rec->w14 = sub_0207a944(0x201, rec->h2 << 3, (rec->h4 - 6) * 8, rec->h18, 0);
    rec->w1c = sub_0207a944(0x1f2, (rec->h2 + 4) * 8, (rec->h4 - 3) * 8, rec->h20, 0);
}
