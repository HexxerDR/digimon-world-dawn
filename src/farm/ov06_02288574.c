/* From src\ov06\func_<ADDR>.c: ov06_02288574, 4 functions 0x02288574-0x02288CD8.
 * Bodies are unchanged. Blocks "CLASH n" are switched off: solve them by hand, see the report. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/ov06.h"
#include "shared/ov14.h"

typedef struct { u16 h0; u16 h2; } S20_02288650;
typedef struct { s32 w0; s32 w4; } S2C_02288650;
typedef struct { u8 p0[2]; s16 a2; u8 p4[2]; s16 a6; } Q_02288650;
typedef struct { u16 h0; s16 h2; s16 h4; s16 h6; s16 h8; } Rb_02288650;
/* The task object */
typedef struct {
    u8 pad0[0x10];
    void *f10; /* called when the task ends */
    u8 pad14[8];
    s32 f1c;
    S20_02288650 *f20;
    s32 f24;
    void *f28;
    S2C_02288650 *f2c;
    void *f30;
    s32 f34;
    u8 f38;
} S02288650;

/* .bss 0x02298A5C: the id of the task */
s32 g_02298a5c;

void func_ov06_022885F4(S02288650 *p);
void func_ov06_02288610(void);

/* 0x02288574 */
void func_ov06_02288574(void *a, s32 b, s32 c, void *d, void *e)
{
    S02288650 *o = sub_02082320(func_ov06_02288650, 0x110);
    o->f10 = func_ov06_02288610;
    o->f1c = b;
    o->f20 = sub_020ceb00(b);
    o->f24 = c;
    o->f28 = d;
    o->f2c = e;
    o->f30 = a;
    o->f38 = 0xFF;
    func_ov06_022885F4(o);
    g_02298a5c = sub_020824b8(o);
}

/* 0x022885F4 */
void func_ov06_022885F4(S02288650 *p)
{
    p->f34 = 0;
    sub_0202ea00(0xc4f);
}

/* 0x02288610 */
void func_ov06_02288610(void)
{
    sub_0208245c();
    sub_0202ea98(0xbbd);
    sub_0202ea98(0xbbb);
    sub_0202ea98(0xc4f);
    g_02298a5c = 0;
}

/* 0x02288650 */
void func_ov06_02288650(void)
{
    S02288650 *o;
    struct { s16 a; s16 b; } sp;
    s16 fl;
    s32 result;
    s32 msg;
    s32 item;
    s32 value;
    Rb_02288650 *ent;
    u16 *buf;
    s32 n;
    S2C_02288650 *p;
    Q_02288650 *q;

    o = sub_0208245c();
    if (sub_0202eafc(0xbbb) != 0) {
        if (o->f38 != 0xff) {
            sub_0203e7d4(o->f38);
            if (D_0214B008 != 0) {
                sub_0203d234(D_0214B008);
                D_0214B008 = 0;
            }
            sub_02051274();
            sub_0202ea98(0xc2a);
            sub_02061ca8(4);
            sub_02061ca8(5);
            sub_02061ca8(6);
            sub_02061ca8(7);
        }
        if (o->f2c != 0) {
            if (o->f2c->w0 != -1) sub_0206622c(o->f2c->w0);
            if (o->f2c->w4 != -1) sub_0206622c(o->f2c->w4);
        }
        sub_020823e8(g_02298a5c);
        return;
    }

    if (o->f2c != 0) {
        q = sub_02062338(o->f2c->w0);
        sp.a = q->a2;
        sp.b = q->a6;
    } else {
        sub_020cd09c(sub_020cd588(o->f30), &sp);
    }

    switch (o->f34) {
    case 0:
        n = o->f20->h2;
        if (n == 0) {
            o->f38 = (u8)sub_0203e578(0x1f5);
        } else if (n == 1) {
            o->f38 = (u8)sub_0203e578(0x1f6);
        } else if (n == 2) {
            o->f38 = (u8)sub_0203e578(0x1f7);
        } else if (n == 3) {
            o->f38 = (u8)sub_0203e578(0x1f9);
        } else {
            o->f38 = (u8)sub_0203e578(0x1f5);
        }
        sub_0203ebf8(o->f38, 0, sp.a);
        sub_0203ebf8(o->f38, 1, sp.b);
        if (o->f2c != 0) {
            sub_0203ebf8(o->f38, 2, (s16)o->f2c->w0);
            sub_0203ebf8(o->f38, 3, (s16)o->f2c->w4);
        }
        sub_0203ebf8(o->f38, 4, (s16)(sub_02032aa4(*(s32 *)o->f28) + 0x2710));
        o->f34 = 1;
        return;
    case 1:
        if (sub_0203e924(o->f38) != 1) o->f34 = 2;
        return;
    case 2:
        o->f38 = (u8)sub_0203e578(o->f20->h0);
        sub_0203ebf8(o->f38, 0, sp.a);
        sub_0203ebf8(o->f38, 1, sp.b);
        if (o->f2c != 0) {
            sub_0203ebf8(o->f38, 2, (s16)o->f2c->w0);
            sub_0203ebf8(o->f38, 3, (s16)o->f2c->w4);
        }
        sub_0203ebf8(o->f38, 4, (s16)(sub_02032aa4(*(s32 *)o->f28) + 0x2710));
        if (o->f24 == 0) {
            fl = 0;
            sub_0202ea00(0xc43);
        } else if (o->f24 == 1) {
            fl = 0;
            sub_0202ea98(0xc43);
        } else if (o->f24 == 2) {
            fl = 1;
            sub_0202ea98(0xc43);
        } else if (o->f24 == 3) {
            fl = 1;
            sub_0202ea00(0xc43);
        } else {
            fl = 0;
            sub_0202ea98(0xc43);
        }
        sub_0203ebf8(o->f38, 5, fl);
        o->f34 = 3;
        return;
    case 3:
        if (sub_0203e924(o->f38) == 1) return;
        o->f38 = 0xff;
        o->f34 = 4;
        return;
    case 4:
        if (sub_0203e908(0xffff8012) != 2) {
            o->f34 = 6;
            return;
        }
        if (sub_0202eafc(0xc27) != 0) {
            o->f34 = 6;
            return;
        }
        if (sub_0202eafc(0xbbb) != 0) {
            o->f34 = 6;
            return;
        }
        ent = sub_020ce9f4(o->f1c);
        item = ent->h0 & 0xff;
        value = 0;
        if (o->f24 == 0) {
            value = ent->h2;
        } else if (o->f24 == 1) {
            value = ent->h4;
        } else if (o->f24 == 2) {
            value = ent->h6;
        } else if (o->f24 == 3) {
            value = ent->h8;
        }
        msg = -1;
        switch (sub_020cec20(ent->h0)) {
        case 1:
            if (value > 0) msg = 0x187;
            else if (value < 0) msg = 0x188;
            break;
        case 2:
            if (value > 0) msg = 0x189;
            else if (value < 0) msg = 0x18a;
            break;
        case 3:
            if (value > 0) msg = 0x18b;
            else if (value < 0) msg = 0xcb;
            break;
        case 4:
            if (value > 0) msg = 0x18c;
            else if (value < 0) msg = 0xcb;
            break;
        case 5:
            if (ent->h0 == 0x51c) msg = 0x18d;
            else if (ent->h0 == 0x51d) msg = 0x18e;
            else if (ent->h0 == 0x51e) msg = 0x18f;
            else if (ent->h0 == 0x51f) {
                if (o->f24 == 1) msg = 0x191;
                else if (o->f24 == 2) msg = 0x190;
                else msg = 0xcb;
            }
            break;
        default:
            break;
        }
        if (msg == -1) {
            o->f34 = 6;
            return;
        }
        sub_0203db84(0, sub_020304ec(o->f28));
        sub_0203db84(1, sub_0203deb4((u16)(item + 0x123)));
        buf = sub_0204a05c(0x10);
        if (value <= 0) value = -value;
        *sub_0203da18(value, buf, 0) = 0xffff;
        sub_0203db84(2, buf);
        sub_0202c1ec(sub_0203deb4((u16)msg), 0, 0xd, 8, 0x4406);
        o->f34 = 5;
        return;
    case 5:
        result = sub_0202cbc4();
        if (sub_0202eafc(0xc27) != 0) result = 0;
        if (sub_0202eafc(0xbbb) != 0) result = 0;
        if (result == -1) return;
        sub_0202cb34();
        o->f34 = 6;
        return;
    case 6:
        sub_020823e8(g_02298a5c);
        return;
    default:
        return;
    }
}
