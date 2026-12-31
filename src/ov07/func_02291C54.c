#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[8];
    s16 idx;
} Sel02291C54;

typedef struct {
    u8 pad0[0x22];
    u16 h22[4];
    u8 pad1[0x2c - 0x2a];
    s32 w2c[4];
} Tab02291C54;

typedef struct {
    u8 pad0[0x20];
    Sel02291C54 *sel;
    Tab02291C54 *tab;
    u16 h28;
    u16 h2a;
} Obj02291C54;

extern struct {
    u8 pad0[8];
    Obj02291C54 *o;
} g_022A4784;

void sub_0204c8ac(s32, s16, s16);
void sub_0206dfe0(s32, u16, s32);
void func_ov07_02291ADC(Obj02291C54 *);
void sub_020677e0(void);

void func_ov07_02291C54(s32 a, s32 b, s32 c)
{
    s32 h;
    s32 changed;
    Obj02291C54 *o;
    Obj02291C54 *g;

    o = g_022A4784.o;
    h = func_020824B8(c);
    changed = 0;
    sub_0208118c();
    sub_0208119c();
    if (a != -1) {
        g = o;
        if (g->sel->idx != a) {
            changed = 1;
            g->sel->idx = a;
        }
    }
    if (changed == 1) {
        sub_0204c8ac(0x37, 5, 0);
        sub_0204c8ac(o->sel->idx + 0x37, 1, 8);
        switch (o->sel->idx) {
        case 0:
            sub_0206dfe0(0, o->tab->h22[0], o->tab->w2c[0]);
            break;
        case 1:
            sub_0206dfe0(0, o->tab->h22[1], o->tab->w2c[1]);
            break;
        case 2:
            sub_0206dfe0(0, o->tab->h22[2], o->tab->w2c[2]);
            break;
        case 3:
            sub_0206dfe0(0, o->tab->h22[3], o->tab->w2c[3]);
            break;
        case 4:
            sub_0206dfe0(0, o->h28, -1);
            break;
        }
    }
    if ((func_02080ABC() & 1) || sub_0202b828(h) != 0) {
        switch (o->sel->idx) {
        case 0:
            if (*(s16 *)&o->tab->h22[0] == -1) {
                return;
            }
            func_ov07_02291ADC(o);
            o->h2a = 0x44c;
            sub_020677e0();
            break;
        case 1:
            if (*(s16 *)&o->tab->h22[1] == -1) {
                return;
            }
            func_ov07_02291ADC(o);
            o->h2a = 0x44c;
            sub_020677e0();
            break;
        case 2:
            if (*(s16 *)&o->tab->h22[2] == -1) {
                return;
            }
            func_ov07_02291ADC(o);
            o->h2a = 0x44c;
            sub_020677e0();
            break;
        case 3:
            if (*(s16 *)&o->tab->h22[3] == -1) {
                return;
            }
            func_ov07_02291ADC(o);
            o->h2a = 0x44c;
            sub_020677e0();
            break;
        case 4:
            return;
        }
    }
}
