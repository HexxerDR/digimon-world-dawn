#include "types.h"
#include "arm9_big_arm9c.h"

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    u8 pad20[4];
    s32 *p24;
    u8 *p28;
    s32 w2c;
    s32 w30;
    s16 h34;
    s16 h36;
    u8 pad38[0xb];
    s8 b43;
    u8 pad44[4];
    s32 w48;
    s32 w4c;
    u8 pad50[3];
    s8 b53;
    u8 pad54[4];
    s32 w58;
} Obj020E4810;

void func_arm9_020E4810(void)
{
    Obj020E4810 *o;
    s32 r5;
    s32 t;

    o = (Obj020E4810 *)sub_0208245c();
    switch (o->state) {
    case 0:
        sub_020d2ee8(5, 0, 0);
        t = sub_020cd588(o->p28);
        sub_0228c7e8(t, 1, 0);
        sub_0228ce64(o->p28 + 0x30, o->w30);
        sub_0228cda8(o->p28 + 0x50, o->w2c, 0);
        sub_020cd50c(o->p28);
        sub_020d2db4();
        sub_0204becc();
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 1;
        return;
    case 1:
        if (sub_020ccba0(1) == 1) return;
        if (sub_020ccba0(0) == 1) return;
        sub_0228c8a8(-1, o->h34, o->h36);
        sub_02286030(0);
        func_arm9_020E4F14(o);
        o->state = 0x3e8;
        return;
    case 0x3e8:
        r5 = sub_020e5064(o);
        if (r5 == 0) return;
        sub_0228c9f0(0, &o->h34, &o->h36);
        sub_0228caa0();
        sub_020e5240(o);
        if (r5 == 1) {
            o->w48 = -1;
            o->state = 0xbb8;
            return;
        }
        if (r5 != 2) return;
        o->w48 = -1;
        o->state = 0x7d0;
        return;
    case 0x7d0:
        sub_020e5294(o);
        o->state = 0x7d1;
        return;
    case 0x7d1:
        if (sub_020e5384(o) >= 0) o->state = 0x7d2;
        return;
    case 0x7d2:
        sub_020e5668(o);
        t = o->b43;
        if (t == 3) {
            o->state = 1;
            return;
        }
        if (t == 1) {
            o->state = 0x1388;
            return;
        }
        if (t == 0) {
            o->w58 = 1;
        } else if (t == 2) {
            o->w58 = 2;
        }
        o->state = 0x1b58;
        return;
    case 0xbb8:
        sub_020e56a4(o);
        o->state = 0xbb9;
        return;
    case 0xbb9:
        if (sub_020e5794(o) >= 0) o->state = 0xbba;
        return;
    case 0xbba:
        sub_020e5a94(o);
        t = o->b53;
        if (t == 2) {
            o->state = 1;
            return;
        }
        if (t == 1) {
            o->state = 0xfa0;
            return;
        }
        if (t == 0) o->state = 0xbbb;
        return;
    case 0xbbb:
        r5 = sub_020e5ad0(o, o->w4c);
        if (sub_020304f4() == 0x28) {
            o->state = 0xbc2;
            return;
        }
        if (func_arm9_02030C20(r5) & 0x10) {
            o->state = 0xbc3;
            return;
        }
        *o->p24 = r5;
        o->w58 = 4;
        o->state = 0x1b58;
        return;
    case 0xbc2:
        sub_0204bfa4(4);
        sub_020d3ab4(0x47, -1);
        o->state = 0xbc4;
        return;
    case 0xbc3:
        sub_0204bfa4(4);
        sub_020d3ab4(0x45, -1);
        o->state = 0xbc4;
        return;
    case 0xbc4:
        if (sub_020d3b28() == 1) return;
        if (sub_020d3ae4(0) == -1) return;
        sub_020d3b34();
        o->state = 1;
        return;
    case 0xfa0:
        sub_02286090();
        sub_0228ce1c();
        o->state = 0xfa1;
        return;
    case 0xfa1:
        t = sub_020e5ad0(o, o->w4c);
        sub_02035ed8(t, 9, 9, 0xe, 0xa, 1);
        o->state = 0xfa2;
        return;
    case 0xfa2:
        if (sub_02036c80() == 1) return;
        sub_02285174(0, 2, 0);
        sub_0228cda8(o->p28 + 0x50, o->w2c, 0);
        o->state = 1;
        return;
    case 0x1388:
        sub_02286090();
        sub_0228ce1c();
        sub_0204f25c(0);
        o->state = 0x1389;
        return;
    case 0x1389:
        sub_020384f0(7, 8, 8, 8, 1);
        o->state = 0x138a;
        return;
    case 0x138a:
        if (sub_0203913c() == 1) return;
        sub_0204ef08(0, -1, 0xe);
        sub_02285174(0, 2, 0);
        sub_0228cda8(o->p28 + 0x50, o->w2c, 0);
        o->state = 1;
        return;
    case 0x1b58:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x1b59;
        return;
    case 0x1b59:
        if (sub_020ccba0(1) == 1) return;
        if (sub_020ccba0(0) == 1) return;
        sub_0228cebc();
        sub_0228ce1c();
        sub_0228c860();
        sub_020d2f58();
        o->state = 0x1b5a;
        return;
    case 0x1b5a:
        if (sub_0228c88c() == 0) return;
        if (sub_020d2f78() != 0) o->state = 0x1b5b;
        return;
    case 0x1b5b:
        func_arm9_020823D8((u8 *)sub_0208245c());
        return;
    default:
        return;
    }
}
