#include "types.h"

extern u8 *func_arm9_020D142C(void);
extern void sub_020d1450(u8 *, s32);
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);
extern void sub_020d28ec(s32, s32, s32, s32);
extern s32 sub_020ccc20(s32, s32, s32, s32, s32);
extern void func_0229310C(s32);
extern s32 func_02293160(void);
extern s32 func_022931AC(void);
extern void func_02293170(void);
extern s32 func_02293190(void);
extern void sub_020d27b0(u8 *);
extern void sub_0202eb88(s32);
extern void func_0228A2D4(s32, s32, s32);
extern void func_0228BBE0(s32, s32);
extern u8 *sub_020cd158(s32);
extern void func_0228BC7C(u8 *, u8 *, u8 *);
extern void sub_0228bd78(s32);
extern void sub_020cc960(s32, s32, s32);
extern s32 sub_020ccba0(s32);
extern s32 sub_020cd124(void);
extern s32 func_0228BCDC(void);
extern void func_0228A3CC(s32, u8 *, u8 *, u8 *);
extern void sub_0228bcc0(s32, s32);
extern s32 func_0228BD68(void);
extern void sub_0204bfa4(s32);
extern void sub_020cca80(s32, s32, s32);
extern void func_0228A3A0(s32, s32);
extern void func_0228BCEC(void);
extern s32 func_0228A384(void);
extern void sub_020cccac(s32, s32);
extern void sub_020d2a70(s32, s32);
extern void sub_020cd50c(u8 *);
extern void sub_020d2db4(void);
extern void sub_0204becc();
extern s32 sub_020cd588(u8 *);
extern void sub_0228c7e8(s32, s32, s32);
extern void sub_0228ce64(u8 *, u8 *);
extern void sub_0228cda8(u8 *, u8 *, s32);
extern void func_0228CB04(void);
extern void func_0228E830(s32);
extern s32 func_0228E8BC(void);
extern s32 func_0228E8D8(void);
extern u32 sub_02080abc(void);
extern void sub_020d2184(u8 *);
extern void sub_020d22ac(u8 *);
extern void sub_020d2488(u8 *);
extern void sub_020d259c(u8 *);
extern void sub_020d26b4(u8 *);
extern void sub_0228cebc(void);
extern void sub_0228ce1c(void);
extern void sub_0228c860(void);
extern s32 sub_0228c88c(void);
extern void func_arm9_0204BF00(void);
extern void sub_020823e8(s32);
extern u8 g_arm9_02135A50[];
extern u8 g_arm9_021393DC[];
extern s32 g_arm9_021F8144[];

typedef struct {
    u8 pad[0x1c];
    s32 state;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
} Obj;

void func_arm9_020D15D0(void)
{
    Obj *o = (Obj *)func_arm9_020D142C();
    s32 a;
    s32 b;
    s32 v;
    s32 h;

    switch (o->state) {
    case 0:
        o->f24 = 0;
        sub_020d1450((u8 *)o, 0x1000);
        return;
    case 0x1000:
        sub_0204e82c(0, 1);
        sub_020d28ec(1, 3, 0x80, 0);
        if (o->f38 < 0) {
            o->f38 = sub_020ccc20(1, 0, 2, 0xf, 6);
        }
        sub_0204e848(0, 1);
        sub_020d28ec(0, 3, 0x80, 0);
        if (o->f3c < 0) {
            o->f3c = sub_020ccc20(0, 0, 2, 0xf, 6);
        }
        func_0229310C(o->f24);
        sub_020d1450((u8 *)o, 0x1001);
        return;
    case 0x1001:
        sub_020d1450((u8 *)o, 0x1002);
        return;
    case 0x1002:
        v = func_02293160();
        o->f30 = v;
        if ((u32)(v - 1) > 1) {
            return;
        }
        o->f24 = func_022931AC();
        func_02293170();
        sub_020d1450((u8 *)o, 0x1003);
        return;
    case 0x1003:
        if (func_02293190() == 0) {
            return;
        }
        if (o->f30 == 2) {
            sub_020d1450((u8 *)o, 0x3025);
            return;
        }
        if (o->f30 != 1) {
            return;
        }
        if (o->f24 == 0) {
            sub_020d1450((u8 *)o, 0x2000);
            return;
        }
        if (o->f24 != 1) {
            return;
        }
        sub_020d1450((u8 *)o, 0x2005);
        return;
    case 0x2005:
    case 0x2006:
    case 0x2007:
    case 0x2008:
    case 0x2009:
        sub_020d27b0((u8 *)o);
        return;
    case 0x2000:
        sub_0202eb88(5);
        sub_020d28ec(1, 3, 0x80, 0);
        if (o->f38 < 0) {
            o->f38 = sub_020ccc20(1, 0, 2, 0xf, 6);
        }
        func_0228A2D4(3, 1, 0);
        sub_0204e848(0, 1);
        sub_020d28ec(0, 3, 0x80, 0);
        if (o->f3c < 0) {
            o->f3c = sub_020ccc20(0, 0, 2, 0xf, 6);
        }
        func_0228BBE0(0xe, 0);
        func_0228BC7C(sub_020cd158(o->f2c), g_arm9_02135A50, g_arm9_021393DC);
        sub_0228bd78(0x64);
        o->f34 = -1;
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        sub_020d1450((u8 *)o, 0x2001);
        return;
    case 0x2001:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_0228bd78(0x65);
        sub_020d1450((u8 *)o, 0x2002);
    case 0x2002:
        b = sub_020cd124();
        a = func_0228BCDC();
        func_0228A3CC(a, sub_020cd158(o->f2c), g_arm9_02135A50, g_arm9_021393DC);
        func_0228BC7C(sub_020cd158(o->f2c), g_arm9_02135A50, g_arm9_021393DC);
        sub_0228bcc0(o->f2c + 1, b);
        v = func_0228BD68();
        if (v == 1) {
            if (b > 1) {
                o->f2c = (o->f2c + b - 1) % b;
            }
            sub_0204bfa4(0);
        } else if (v == 2) {
            if (b > 1) {
                o->f2c = (o->f2c + b + 1) % b;
            }
            sub_0204bfa4(0);
        } else if (v == 4) {
            o->f34 = 0;
            sub_0204bfa4(1);
        } else if (v == 3) {
            o->f34 = 1;
            sub_0204bfa4(3);
        }
        if (o->f34 < 0) {
            return;
        }
        sub_0228bd78(0x64);
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        sub_020d1450((u8 *)o, 0x2003);
        return;
    case 0x2003:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (sub_020ccba0(0) == 1) {
            return;
        }
        func_0228A3A0(1, 0);
        func_0228BCEC();
        sub_020d1450((u8 *)o, 0x2004);
        return;
    case 0x2004:
        if (func_0228A384() == 0) {
            return;
        }
        h = o->f38;
        if (h >= 0) {
            sub_020cccac(1, h);
            o->f38 = -1;
        }
        sub_020d2a70(1, 3);
        if (o->f3c >= 0) {
            sub_020cccac(0, o->f3c);
            o->f3c = -1;
        }
        sub_020d2a70(0, 3);
        if (o->f34 == 1) {
            sub_020d1450((u8 *)o, 0x1000);
        } else {
            sub_020d1450((u8 *)o, 0x3000);
        }
        return;
    case 0x3000:
        sub_0204e82c(0, 1);
        sub_020d28ec(1, 3, 0x95, 0);
        func_0228BBE0(1, 1);
        func_0228BC7C(sub_020cd158(o->f2c), g_arm9_02135A50, g_arm9_021393DC);
        sub_020cd50c(sub_020cd158(o->f2c));
        sub_020d2db4();
        sub_0204becc();
        sub_020cc960(1, 0, 4);
        sub_020d1450((u8 *)o, 0x3001);
        return;
    case 0x3001:
        sub_0228c7e8(sub_020cd588(sub_020cd158(o->f2c)), 1, 0);
        sub_0228ce64(sub_020cd158(o->f2c) + 0x30, g_arm9_021393DC);
        sub_0228cda8(sub_020cd158(o->f2c) + 0x50, g_arm9_02135A50, 1);
        func_0228CB04();
        o->f28 = 0;
        func_0228E830(0);
        sub_020cc960(0, 0, 4);
        sub_020d1450((u8 *)o, 0x3002);
        return;
    case 0x3002:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (func_0228E8BC() == 0) {
            return;
        }
        v = func_0228E8D8();
        o->f28 = v;
        a = v & 0xFFFF0000;
        if (a == 0) {
            sub_020cca80(1, 0, 4);
            sub_020cca80(0, 0, 4);
            sub_020d1450((u8 *)o, 0x3023);
            return;
        }
        if (a == 0x10000) {
            if (v == 0x10000) {
                sub_020d1450((u8 *)o, 0x3008);
                return;
            }
            if (v != 0x10001) {
                return;
            }
            sub_020d1450((u8 *)o, 0x301e);
            return;
        }
        if (a != 0x20000) {
            return;
        }
        if (v == 0x20000) {
            sub_020d1450((u8 *)o, 0x300d);
            return;
        }
        if (v == 0x20001) {
            sub_020d1450((u8 *)o, 0x3014);
            return;
        }
        if (v == 0x20002) {
            sub_020d1450((u8 *)o, 0x3019);
            return;
        }
        if (v != 0x20003) {
            return;
        }
        sub_020d1450((u8 *)o, 0x3019);
        return;
    case 0x3003:
        func_0228BCEC();
        sub_020d1450((u8 *)o, 0x3004);
        return;
    case 0x3004:
        sub_020d1450((u8 *)o, 0x3005);
        return;
    case 0x3005:
        if ((sub_02080abc() & 2) == 0) {
            return;
        }
        sub_020d1450((u8 *)o, 0x3006);
        return;
    case 0x3006:
        sub_020d1450((u8 *)o, 0x3007);
        return;
    case 0x3007:
        func_0228BBE0(1, 1);
        func_0228BC7C(sub_020cd158(o->f2c), g_arm9_02135A50, g_arm9_021393DC);
        func_0228E830(o->f28);
        sub_020d1450((u8 *)o, 0x3002);
        return;
    case 0x3008:
    case 0x3009:
    case 0x300a:
    case 0x300b:
    case 0x300c:
        sub_020d2184((u8 *)o);
        return;
    case 0x300d:
    case 0x300e:
    case 0x300f:
    case 0x3010:
    case 0x3011:
    case 0x3012:
    case 0x3013:
        sub_020d22ac((u8 *)o);
        return;
    case 0x3014:
    case 0x3015:
    case 0x3016:
    case 0x3017:
    case 0x3018:
        sub_020d2488((u8 *)o);
        return;
    case 0x3019:
    case 0x301a:
    case 0x301b:
    case 0x301c:
    case 0x301d:
        sub_020d259c((u8 *)o);
        return;
    case 0x301e:
    case 0x301f:
    case 0x3020:
    case 0x3021:
    case 0x3022:
        sub_020d26b4((u8 *)o);
        return;
    case 0x3023:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_0204becc(0x1c);
        func_0228BCEC();
        sub_0228cebc();
        sub_0228ce1c();
        sub_0228c860();
        sub_020d1450((u8 *)o, 0x3024);
        return;
    case 0x3024:
        if (sub_0228c88c() == 0) {
            return;
        }
        sub_0202eb88(5);
        if (o->f28 == 0) {
            sub_020d1450((u8 *)o, 0x2000);
            return;
        }
        if (o->f28 != 1) {
            return;
        }
        sub_020d1450((u8 *)o, 0x3025);
        return;
    case 0x3025:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        func_arm9_0204BF00();
        h = o->f38;
        if (h >= 0) {
            sub_020cccac(1, h);
            o->f38 = -1;
        }
        sub_020d2a70(1, 3);
        if (o->f3c >= 0) {
            sub_020cccac(0, o->f3c);
            o->f3c = -1;
        }
        sub_020d2a70(0, 3);
        sub_020823e8(g_arm9_021F8144[0]);
        return;
    }
}
