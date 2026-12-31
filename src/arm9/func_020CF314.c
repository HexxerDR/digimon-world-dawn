#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u16 a;
    s16 b;
    s16 c;
    u8 d;
    u8 e;
    u8 f;
    u8 g;
    s16 h;
    s16 i;
    u16 pade;
} Ent020CF314;

typedef struct {
    s32 w0;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1a;
    s32 w1c;
} Rec020CF314;

typedef struct {
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 6;
    u8 pad1[3];
    s32 w4;
    Rec020CF314 *p8;
    s32 wc;
    s32 arr[8];
    u8 pad30[8];
} Slot020CF314;

typedef struct {
    u8 f0 : 1;
} Fl020CF314;

typedef struct {
    u8 pad0[0x1c];
    Slot020CF314 *list;
} Obj020CF314;

extern s32 g_arm9_021F7F80;
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern Obj020CF314 *sub_02082478(s32);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_02007528(void *, s32, s32);
extern u16 sub_0207aaa8(u16, s32, s32, u16, u16);
extern void sub_0207d358(s32, u16);
extern void sub_0207d298(s32, u16);
extern void sub_0207c078(s32, s16, s32);
extern u16 sub_0207a944(s32, s32, s32, u16, u16);
extern void sub_0207d320(s32, u16);
extern void sub_0207D260(s32, u16);
extern void sub_0207c034(s32, s16, s32);

s32 func_arm9_020CF314(Ent020CF314 *ent, s32 count, s32 base, s32 flag)
{
    Obj020CF314 *obj;
    Slot020CF314 *s;
    s32 found;
    s32 i;
    s32 off;
    s32 k;
    s32 r;
    u32 x;
    s32 p;

    if (g_arm9_021F7F80 == 0) {
        return -1;
    }
    if (ent == 0 || count <= 0) {
        return -1;
    }
    obj = sub_02082478(g_arm9_021F7F80);
    found = -1;
    i = 0;
    off = 0;
    while (i < 8 && found == -1) {
        Fl020CF314 *q = (Fl020CF314 *)obj->list;
        if (q[off].f0 == 0) {
            found = i;
        }
        off += 0x38;
        i++;
    }
    if (found == -1) {
        return -1;
    }
    s = (Slot020CF314 *)((u8 *)obj->list + found * 0x38);
    s->f0 = 1;
    s->f1 = (flag != 0) ? 1 : 0;
    s->w4 = 0;
    s->wc = count;
    s->p8 = 0;
    if (s->wc > 0) {
        p = sub_020c6d68(g_arm9_0218EA0C[0], s->wc << 5, 4);
        if (p != 0) {
            sub_020807b4();
        }
        if (sub_0202a5f4() != 0) {
            x = sub_020807f4();
            if (x <= g_arm9_0218EA10[0]) {
                x = g_arm9_0218EA10[0];
            }
            g_arm9_0218EA10[0] = x;
        }
        s->p8 = (Rec020CF314 *)p;
        sub_02007528((void *)p, 0, s->wc << 5);
    }
    k = 0;
    do {
        s->arr[k] = 0;
        k++;
    } while (k < 8);
    i = 0;
    if (count > 0) {
        do {
            if (s->f1 == 1) {
                r = sub_0207aaa8(ent[i].a, ent[i].b, ent[i].c, base + ent[i].d, ent[i].e);
                sub_0207d358(r, ent[i].f);
                sub_0207d298(r, ent[i].g);
                if (ent[i].h >= 0) {
                    sub_0207c078(r, ent[i].h, ent[i].i);
                }
            } else {
                r = sub_0207a944(ent[i].a, ent[i].b, ent[i].c, base + ent[i].d, ent[i].e);
                sub_0207d320(r, ent[i].f);
                sub_0207D260(r, ent[i].g);
                if (ent[i].h >= 0) {
                    sub_0207c034(r, ent[i].h, ent[i].i);
                }
            }
            s->p8[i].w0 = r;
            s->p8[i].h4 = ent[i].b;
            s->p8[i].h6 = ent[i].c;
            s->p8[i].h8 = -1;
            s->p8[i].ha = -1;
            s->p8[i].hc = 0;
            s->p8[i].he = 0;
            s->p8[i].h10 = 100;
            s->p8[i].h12 = 100;
            s->p8[i].h14 = 100;
            s->p8[i].h16 = 100;
            s->p8[i].h18 = -1;
            s->p8[i].h1a = -1;
            i++;
        } while (i < count);
    }
    return found;
}
