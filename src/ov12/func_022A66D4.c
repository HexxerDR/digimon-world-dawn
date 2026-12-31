#include "types.h"

typedef struct {
    s32 w0;
    s32 id;
    u8 pad8[0x3C - 8];
    s32 hp;
    s32 hpMax;
    s16 mp;
    s16 mpMax;
    s16 stat48;
    s16 stat4A;
    s16 stat4C;
    s16 stat4E;
    s16 unk50;
    s16 stat52;
    u8 pad54[0x76 - 0x54];
    s16 level;
    u8 pad78[0x9C - 0x78];
    s32 exp;
    u8 padA0[0x120 - 0xA0];
    u16 flags;
    u8 pad122[0x164 - 0x122];
} Mon022A66D4;

typedef struct {
    s32 kind;
    u8 pad4[0xC];
    u16 area;
} Info022A66D4;

extern void sub_020075BC(void *src, void *dst, s32 size);
extern Info022A66D4 *sub_020d9b24(void);
extern s32 sub_020cc8c4(void);
extern s32 sub_020cc8cc(void);
extern void sub_02030B7C(Mon022A66D4 *p, u16 mask);
extern void sub_02033208(s32 id);
extern void sub_020330b8(s32 id);
extern void sub_020D9AC4(void);
extern s32 sub_02055810(Mon022A66D4 *p, s16 level);

void func_ov12_022A66D4(Mon022A66D4 *p, Mon022A66D4 *src)
{
    s32 t;
    s32 div;
    s32 up;
    s16 old;

    t = p->w0;
    sub_020075BC(src, p, sizeof(*p));
    p->w0 = t;
    if (!(p->flags & 0x80)) {
        div = 10;
        if (sub_020d9b24()->kind == 1) {
            if (sub_020cc8c4() == 1 && (sub_020d9b24()->area & 0xF) == 0) {
                div = 5;
            }
            if (sub_020cc8cc() == 1 && (sub_020d9b24()->area & 0xF) == 1) {
                div = 5;
            }
        }
        p->hpMax += p->hpMax / div;
        if (p->hpMax >= 9999) {
            p->hpMax = 9999;
        }
        p->hp = p->hpMax;
        p->mpMax += p->mpMax / div;
        if (p->mpMax >= 9999) {
            p->mpMax = 9999;
        }
        p->mp = p->mpMax;
        p->stat48 += (s16)(p->stat48 / div);
        if (p->stat48 >= 999) {
            p->stat48 = 999;
        }
        p->stat4A += (s16)(p->stat4A / div);
        if (p->stat4A >= 999) {
            p->stat4A = 999;
        }
        p->stat4C += (s16)(p->stat4C / div);
        if (p->stat4C >= 999) {
            p->stat4C = 999;
        }
        p->stat4E += (s16)(p->stat4E / div);
        if (p->stat4E >= 999) {
            p->stat4E = 999;
        }
        old = p->stat52;
        up = old / div;
        p->stat52 += (s16)up;
        if (p->stat52 >= 99) {
            p->stat52 = 99;
        }
        if (up > 0 && p->level < 99 && p->level == old) {
            p->exp = sub_02055810(p, p->level);
        }
    }
    sub_02030B7C(p, 0x80);
    sub_02033208(p->id);
    sub_020330b8(p->id);
    sub_020D9AC4();
}

