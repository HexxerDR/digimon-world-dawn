/* Merged source file: arm9 0x0205FAF0-0x0206016C, 13 functions.
 *   .rodata 0x021191D8-0x021191DC   the empty text
 *   .bss    0x02170F28-0x02170F38   the task ids of the four lists
 * Up to four lists of texts, each drawn by a task of its own; at the end two builders of tables by species number.
 * The edge to the file behind is a guess. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"
#include "shared/arm9_args.h"

/* one line of a list */
typedef struct E0205FD44 {
    s32 w0;
    u16 h4;
    u8 pad6[4];
    u16 ha;
    u16 hc;
    u8 padE[4];
    s16 h12;
    s16 h14;
    u8 pad16[6];
    void *w1c;
    void *w20;
} E0205FD44;

/* the task of a list */
typedef struct O0205FD44 {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[8];
    u16 state;
    u8 b1e;
    u8 b1f;
    s16 h20;
    u16 h22;
    u16 **p24;
    s16 *p28;
    s16 h2c;
    s16 h2e;
    s16 h30;
    u8 pad32[2];
    s16 *p34;
    u16 h38;
    u16 h3a;
    s16 h3c;
    s16 h3e;
    s16 h40;
    u8 pad42[2];
    E0205FD44 *p44;
    u8 b48;
    u8 b49;
    u8 b4a[8];
} O0205FD44;

/* what a list is opened with */
typedef struct {
    u16 **w0;
    s16 *w4;
    u8 b8;
    u8 b9;
    s16 ha;
    u16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    s16 *w14;
    u16 h18;
    u16 h1a;
    s16 h1c;
    u8 pad1e[2];
    E0205FD44 *w20;
    u8 b24;
    u8 b25[8];
} C0205FB14;

void func_arm9_0205FC94(void);
void func_arm9_0205FCD4(O0205FD44 *o);
void func_arm9_0205FD44(O0205FD44 *o);
O0205FD44 *func_arm9_02060024(s32 a);

const u16 data_021191D8[2] = { 0, 0xffff }; /* the empty text */
s32 data_02170F28[4];

/* 0x0205FAF0 */
void func_arm9_0205FAF0(void) {
    s32 i = 0;
    do {
        data_02170F28[i] = -1;
        i = i + 1;
    } while (i < 4);
}

/* 0x0205FB14 */
s32 func_arm9_0205FB14(C0205FB14 *p)
{
    s32 i;
    O0205FD44 *o;
    s32 k;
    s32 *slot;

    slot = 0;
    i = 0;
    do {
        if (data_02170F28[i] == -1) {
            slot = &data_02170F28[i];
            break;
        }
        i++;
    } while (i < 4);
    if (slot == 0) {
        return -1;
    }
    o = sub_02082320(func_arm9_0205FC94, 0x11f);
    *slot = sub_020824b8(o);
    k = 0;
    o->w10 = 0;
    o->state = 0;
    o->b1e = p->b8;
    o->b1f = p->b9;
    o->h20 = p->ha;
    o->h22 = p->hc;
    o->p24 = p->w0;
    o->p28 = p->w4;
    o->h2c = p->he;
    o->h2e = p->h10;
    o->h30 = p->h12;
    o->p34 = p->w14;
    o->h3c = p->h1c;
    o->h3e = -1;
    o->h40 = p->h12 - p->h10;
    o->b49 = 0;
    o->b48 = p->b24;
    o->h38 = p->h18;
    o->h3a = p->h1a;
    o->p44 = p->w20;
    do {
        o->b4a[k] = p->b25[k];
        k++;
    } while (k < 8);
    func_arm9_0205FD44(o);
    return *slot;
}

/* 0x0205FC44 */
void func_arm9_0205FC44(s32 h)
{
    O0205FD44 *p = func_arm9_02060024(h);
    s32 i;
    if (p == 0) {
        return;
    }
    func_arm9_0205FCD4(p);
    sub_020823d8(p);
    i = 0;
    do {
        if (h == data_02170F28[i]) {
            data_02170F28[i] = -1;
            return;
        }
        i++;
    } while (i < 4);
}

/* 0x0205FC94 */
void func_arm9_0205FC94(void)
{
    O0205FD44 *p;
    u16 v;
    p = sub_0208245c();
    v = p->state;
    if (v != 0) {
        if (v == 1) {
            return;
        }
        return;
    }
    if (p->h3c != p->h3e) {
        func_arm9_0205FCD4(p);
    }
    func_arm9_0205FD44(p);
}

/* 0x0205FCD4 */
void func_arm9_0205FCD4(O0205FD44 *o)
{
    s32 i = 0;
    s32 off;
    if (o->h2e > 0) {
        off = 0;
        do {
            E0205FD44 *e = (E0205FD44 *)((u8 *)o->p44 + off);
            if (e->h12 != 0 && e->h14 != 0) {
                sub_02051bc4(e);
                sub_0201a154((u8 *)o->p44 + off, 0, 0x28);
            }
            i++;
            off += 0x28;
        } while (i < o->h2e);
    }
}

/* 0x0205FD44 */
void func_arm9_0205FD44(O0205FD44 *o)
{
    s32 i;
    s32 id;
    E0205FD44 *e;
    E0205FD44 *base;
    s32 off;
    s32 j;
    u16 *buf;
    s32 k;

    if (o->h3c == o->h3e && o->b49 == 0) {
        return;
    }
    i = 0;
    o->b49 = 0;
    o->h3e = o->h3c;
    if (o->h2e <= 0) {
        return;
    }
    off = i;
    j = i;
    do {
        base = o->p44;
        id = o->p28[o->h3c + i];
        e = (E0205FD44 *)((u8 *)base + off);
        e->h4 = o->b1e;
        e->ha = o->h20 + i * (o->b1f * 2);
        e->hc = o->h22;
        e->h12 = o->b1f;
        e->h14 = 2;
        e->w1c = sub_0204a05c(o->b1f << 6);
        e->w20 = sub_0204a05c(o->b1f << 2);
        e->w0 = o->h38;
        sub_02051330(e);
        if (o->b4a[i] != 0) {
            if (o->b4a[i] == 1) {
                sub_0205297c();
            }
        } else {
            if (id == -3) {
                sub_0205297c();
            } else if (o->h3a == 1) {
                sub_020529ac();
            }
        }
        if (id == -1) {
            sub_02052a0c(e, data_021191D8, 0, 9999);
        } else if (id == -2) {
            buf = sub_0204a05c((o->b1f + 1) * 2);
            for (k = 0; k < o->b1f; k++) {
                buf[k] = 0x18;
            }
            buf[o->b1f] = 0xffff;
            sub_02052a0c(e, buf, 0, 9999);
        } else {
            sub_02052a0c(e, o->p24[id], 0, 9999);
        }
        if (o->b48 == 0xff) {
            sub_02052474(o->p34[j], o->p34[j + 1], e);
        } else {
            sub_020525b0(e, o->p34[j], o->p34[j + 1], o->b48);
        }
        if (o->b4a[i] != 0) {
            if (o->b4a[i] == 1) {
                sub_02052994();
            }
        } else {
            if (id == -3) {
                sub_02052994();
            } else if (o->h3a == 1) {
                sub_020529c4();
            }
        }
        i = i + 1;
        off = off + 0x28;
        j = j + 2;
    } while (i < o->h2e);
}

/* 0x0205FFA0 */
void func_arm9_0205FFA0(s32 h, s32 top)
{
    O0205FD44 *r = func_arm9_02060024(h);
    if (r != 0) {
        r->h3c = top;
    }
}

/* 0x0205FFB8 */
void func_arm9_0205FFB8(s32 h)
{
    O0205FD44 *r = func_arm9_02060024(h);
    if (r != 0) {
        r->b49 = 1;
    }
}

/* 0x0205FFD0 */
void func_arm9_0205FFD0(s32 a, s16 b, u8 c)
{
    O0205FD44 *r;
    r = func_arm9_02060024(a);
    if (r == 0) {
        return;
    }
    if (b < 0 || b >= 8) {
        return;
    }
    r->b4a[b] = c;
}

/* 0x02060004 */
void func_arm9_02060004(s32 a, s16 *ids) {
    O0205FD44 *p = func_arm9_02060024(a);
    if (p != NULL) {
        p->p28 = ids;
        p->b49 = 1;
    }
}

/* 0x02060024 */
O0205FD44 *func_arm9_02060024(s32 a)
{
    s32 i;
    if (a == -1) {
        return 0;
    }
    i = 0;
    do {
        if (a == data_02170F28[i]) {
            return sub_02082478(a);
        }
        i = i + 1;
    } while (i < 4);
    return 0;
}

/* 0x0206006C */
u16 **func_arm9_0206006C(void)
{
    s32 i;
    u16 **p;
    u32 v;

    p = sub_020c6d68(g_0218EA0C, 0x7d4, -16);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    for (i = 0; i < 0x1f5; i++) {
        p[i] = sub_0203d720(i);
    }
    return p;
}

/* 0x020600F4 */
u16 *func_arm9_020600F4(u16 **tbl)
{
    u16 *p;
    s32 i;
    s32 n;
    u32 t;
    p = sub_020c6d68(g_0218EA0C, 0x3ea, -16);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        t = sub_020807f4();
        if (t <= g_0218EA10) {
            t = g_0218EA10;
        }
        g_0218EA10 = t;
    }
    i = 0;
    n = i;
    for (; i < 0x1f5; i++) {
        if (*tbl[i] != 0) {
            p[i] = n;
            n++;
        }
    }
    return p;
}
