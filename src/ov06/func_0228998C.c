#include "types.h"
#include "ov06_v.h"

typedef struct { s32 a; s32 b; s16 h; s16 pad; } E0228998C;
typedef struct { u8 pad0[0x2c]; s32 f2c; u8 pad30[4]; s32 f34; u8 pad38[8]; s16 f40; s16 f42; s16 f44; u8 pad46[2]; E0228998C *f48; s32 f4c; } S0228998C;
extern s32 g_0218ea0c;
extern u32 g_0218ea10;
extern void sub_02289ba8(S0228998C *);
extern E0228998C *sub_020c6d68(s32, s32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern u32 sub_020cd4cc(s32);
extern u32 sub_020cd468(s32);
extern s32 sub_0203decc(u16);
extern s32 sub_020cd588(s32);
extern s32 sub_020cd50c(s32);

void func_ov06_0228998C(S0228998C *o)
{
    E0228998C *p;
    s32 i;
    s32 n;
    if (o->f48 != 0) {
        sub_02289ba8(o);
    }
    o->f4c = 0;
    p = sub_020c6d68(g_0218ea0c, 0xcc, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u32 v = sub_020807f4();
        if (v <= g_0218ea10) {
            v = g_0218ea10;
        }
        g_0218ea10 = v;
    }
    i = 0;
    o->f48 = p;
    do {
        o->f48[i].a = -1;
        i++;
    } while (i < 0x11);
    if (o->f34 == 0) {
        u32 mask;
        mask = sub_020cd4cc(o->f2c);
        n = 0;
        i = 0;
        do {
            if (i != 0 && (mask & (1 << i))) {
                o->f48[n].a = i;
                o->f48[n].b = sub_0203decc(o->f48[n].a);
                o->f48[n].h = (o->f48[n].a == sub_020cd588(o->f2c)) ? 2 : 1;
                n++;
            }
            i++;
        } while (i < 0x11);
    } else {
        u32 mask;
        mask = sub_020cd468(o->f2c);
        n = 0;
        if (sub_020cd50c(o->f2c) != 0) {
            o->f48[0].a = n;
            o->f48[0].b = sub_0203decc(o->f48[0].a + 0x11);
            o->f48[0].h = n;
            n++;
        }
        i = 1;
        do {
            if (mask & (1 << i)) {
                o->f48[n].a = i;
                o->f48[n].b = sub_0203decc(o->f48[n].a + 0x11);
                o->f48[n].h = (o->f48[n].a == sub_020cd50c(o->f2c)) ? 2 : 1;
                n++;
            }
            i++;
        } while (i < 9);
    }
    o->f4c = n;
    o->f40 = 0;
    o->f42 = 0;
    o->f44 = 0;
}
