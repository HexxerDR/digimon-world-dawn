#include "types.h"
#include "ov06_v.h"

typedef struct { s32 f0; u16 f4; u16 pad6; s32 f8; s32 fc; s32 f10; u16 f14; u8 f16; u8 f17; } E022921BC;
typedef struct { u8 pad0[0x30]; s32 f30; u8 pad34[0x10]; u16 f44; u16 f46; u16 f48; u8 pad4a[2]; E022921BC *f4c; s32 f50; } S2_022921BC;
typedef struct { s32 a; u16 b; u8 pad6[0xe]; } T022921BC;
typedef struct { u8 pad0[0x3c14]; T022921BC tbl[0x32]; } G022921BC;
extern s32 g_0218ea0c;
extern u32 g_0218ea10;
extern G022921BC g_021357c8;
extern E022921BC *sub_020c6d68(s32, s32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern s32 sub_020ce934(u16);
extern s32 sub_0203defc(u16);
extern s32 sub_020ce964(s32);
extern s32 sub_020cda0c(s32);
extern u8 sub_02292188(s32);

static inline int Eq22(s32 a, s32 b) { return a == b; } /* fo153 */
void func_ov06_022921BC(S2_022921BC *o)
{
    E022921BC *p;
    s32 i;
    s32 n;
    o->f50 = 0;
    p = sub_020c6d68(g_0218ea0c, 0x4b0, 4);
    if (p != 0) {
        sub_020807b4();
    }
    n = sub_0202a5f4();
    if (n != 0) {
        u32 v;
        v = sub_020807f4();
        if (v <= g_0218ea10) {
            v = g_0218ea10;
        }
        g_0218ea10 = v;
    }
    i = 0;
    o->f4c = p;
    do {
        o->f4c[i].f0 = 0;
        i++;
    } while (i < 0x32);
    n = 0;
    do {
        o->f4c[n].f0 = g_021357c8.tbl[n].a;
        if (o->f4c[n].f0 == 0) {
            break;
        }
        o->f4c[n].f4 = g_021357c8.tbl[n].b;
        o->f4c[n].f8 = sub_0203defc(sub_020ce934(o->f4c[n].f4));
        o->f4c[n].fc = sub_020ce964(o->f4c[n].f4);
        o->f4c[n].f10 = sub_020cda0c(o->f4c[n].f0);
        if (o->f4c[n].f10 == 0 || Eq22(o->f4c[n].f10, o->f30)) {
            o->f4c[n].f14 = 0x80;
        } else {
            o->f4c[n].f14 = 0x40;
        }
        if (o->f30 == 0) {
            o->f4c[n].f14 = 0x80;
        }
        o->f4c[n].f16 = sub_02292188(o->f4c[n].f10);
        o->f4c[n].f17 = sub_02292188(o->f30);
        n++;
        o->f50 = o->f50 + 1;
    } while (n < 0x32);
    o->f44 = 0;
    o->f46 = 0;
    o->f48 = 0;
}


