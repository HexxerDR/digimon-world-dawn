#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u16 h6;
    s32 w8;
    s32 wc;
    u16 h10;
    u16 h12;
    s16 h14;
    s16 h16;
    u16 h18;
    u16 h1a;
    u16 h1c;
    u8 pad1e[2];
    u8 b20[0x28];
    u8 b48[0x28];
    u8 b70[0x28];
} Rec0206E700;

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    u16 h6;
    u16 h8;
    u16 ha;
    s16 hc;
    s16 he;
    u16 h10;
    u16 h12;
} In0206E700;

typedef struct {
    u8 pad0[3];
    u8 b3;
} Q0206E700;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} T0206E700;

extern Rec0206E700 g_arm9_0217ECDC[];
extern Q0206E700 *sub_02032ccc(void);
extern void sub_0201A154(u8 *, s32, s32);
extern T0206E700 *sub_0204fbdc(u8);
extern u16 sub_0207aaa8(u16, s32, s32, u16, u16);
extern s32 sub_0206ea90(u16);
extern void sub_0207c078(s32, s32, s32);
extern s32 sub_02033724(u8, s16, s16, u16, s32);
extern u16 sub_0207a944(s32, s32, s32, u16, u16);
extern void sub_0207c034(s32, s32, s32);
extern s32 sub_020336b4(u8, s16, s16, u16, s32);

void func_arm9_0206E700(s16 idx, In0206E700 *in)
{
    Rec0206E700 *rec;
    Q0206E700 *q;
    T0206E700 *t;

    rec = &g_arm9_0217ECDC[idx];
    if (rec->b1 & 1) {
        return;
    }
    rec->b0 = in->b0;
    rec->b1 = 3;
    rec->h2 = in->h2;
    rec->h4 = in->h4;
    rec->h6 = in->h6;
    q = sub_02032ccc();
    rec->h10 = in->h8;
    rec->h12 = in->ha;
    rec->h14 = in->hc;
    rec->h16 = in->he;
    rec->h18 = in->h10;
    rec->h1a = in->h12;
    rec->h1c = 0xae;
    sub_0201A154(rec->b20, 0, 0x28);
    sub_0201A154(rec->b48, 0, 0x28);
    sub_0201A154(rec->b70, 0, 0x28);
    if (rec->b0 != 0xff) {
        t = sub_0204fbdc(rec->b0);
        if (rec->h1a & 1) {
            rec->w8 = sub_0207aaa8(0x200, (t->he + (rec->h2 + 1)) * 8, (t->h10 + (rec->h4 + 1)) * 8, rec->h10, 0);
            sub_0207c078(rec->w8, sub_0206ea90(rec->h6), -1);
            if (q == 0) {
                rec->wc = -1;
                return;
            }
            rec->wc = sub_02033724(q->b3, (t->he + (rec->h2 + 7)) * 8, (t->h10 + (rec->h4 + 0xe)) * 8, in->ha, 0xffff);
            return;
        }
        rec->w8 = sub_0207a944(0x200, (t->he + (rec->h2 + 1)) * 8, (t->h10 + (rec->h4 + 1)) * 8, rec->h10, 0);
        sub_0207c034(rec->w8, sub_0206ea90(rec->h6), -1);
        if (q == 0) {
            rec->wc = -1;
            return;
        }
        rec->wc = sub_020336b4(q->b3, (t->he + (rec->h2 + 7)) * 8, (t->h10 + (rec->h4 + 0xe)) * 8, in->ha, 0xffff);
        return;
    }
    if (rec->h1a & 1) {
        rec->w8 = sub_0207aaa8(0x200, (rec->h2 + 1) * 8, (rec->h4 + 10) * 8, rec->h10, 0);
        sub_0207c078(rec->w8, sub_0206ea90(rec->h6), -1);
        if (q == 0) {
            rec->wc = -1;
            return;
        }
        rec->wc = sub_02033724(q->b3, (rec->h2 + 7) * 8, (rec->h4 + 0xe) * 8, in->ha, 0xffff);
        return;
    }
    rec->w8 = sub_0207a944(0x200, (rec->h2 + 1) * 8, (rec->h4 + 10) * 8, rec->h10, 0);
    sub_0207c034(rec->w8, sub_0206ea90(rec->h6), -1);
    if (q == 0) {
        rec->wc = -1;
        return;
    }
    rec->wc = sub_020336b4(q->b3, (rec->h2 + 7) * 8, (rec->h4 + 0xe) * 8, in->ha, 0xffff);
}
