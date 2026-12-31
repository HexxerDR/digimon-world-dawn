#include "types.h"

struct Ov12St {
    u8 pad0[0x20];
    s32 *f20;
    s32 *f24;
    s32 *f28;
    s32 *f2c;
    s32 f30;
    u8 pad1[0x14];
    s32 f48;
    u8 pad2[0x0c];
    u16 f58;
    u16 f5a;
    s16 f5c;
};

extern s32 sub_020D99EC(void);
extern s32 *sub_02032AE4(s32);
extern void sub_020075BC(s32, s32, s32);
extern void sub_02285088(s32 *, s32, s32);
extern void sub_020D9A2C(void);
extern s32 sub_020D9A90(void);
extern void sub_020D9A84(s32, s32, s32);
extern void sub_0202C1A8(s32, s32, s32, s32, s32, u16);
extern void sub_022A6B40(struct Ov12St *);
extern void sub_022A6D28(struct Ov12St *);
extern void sub_02286090(void);
extern s32 sub_020304EC(s32);
extern void sub_0203DB84(s16, s32);
extern s32 sub_0205B340(void);
extern void sub_0202CB34(void);
extern s32 sub_0202CBC4(void);
extern u32 sub_02080ABC(void);
extern s32 sub_020D9C24(void);
extern void sub_022A6954(s32 *, s32 *);
extern s32 sub_0208114C(void);
extern void sub_020E92E4(void);
extern s32 sub_020D9A54(void);
extern s32 sub_0203DF14(u16);
extern void sub_0202C1EC(s32, s16, s8, s8, u16);

void func_ov12_022A99E4(struct Ov12St *p) {
    s32 r;
    u16 st;
    s32 v;

    r = sub_020D99EC();
    st = p->f5a;
    switch (st) {
    case 0:
        sub_020075BC((s32)sub_02032AE4(p->f48), (s32)p->f2c, 0x164);
        *p->f2c = 0;
        sub_02285088(p->f2c, 0xa, 0);
        p->f5a++;
        return;
    case 1:
        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->f5a = 0x2328;
            return;
        }
        if (sub_020D9A90() == 1) {
            return;
        }
        sub_020D9A84(p->f30, 0x164, 1);
        p->f5a++;
        return;
    case 2:
        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->f5a = 0x2328;
            return;
        }
        v = (sub_020D9A90() == 0);
        if (v == 1) {
            return;
        }
        sub_022A6B40(p);
        p->f5a = 0xa;
        return;
    case 0xa:
        if (r == 0) {
            return;
        }
        if (r & 1) {
            sub_020D9A2C();
        }
        sub_022A6D28(p);
        p->f5a = 0x2328;
        return;
    case 0xb:
        p->f5a = 0x14;
        return;
    case 0xc:
        sub_02286090();
        p->f5a = 0x1e;
        return;
    case 0x14:
        sub_02286090();
        p->f5a++;
        return;
    case 0x15:
        sub_0203DB84(0, sub_020304EC(p->f30));
        sub_0203DB84(1, sub_0205B340());
        sub_0202C1A8(0x77, 1, 0xa, 8, 0xa, 0);
        p->f5a++;
        return;
    case 0x16: {

        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->f5a = 0x2328;
            return;
        }
        if (p->f28[1] == -1) {
            sub_0202CB34();
            p->f5a = 0;
        }
        switch (sub_0202CBC4()) {
        case 0:
            sub_0202CB34();
            p->f5a = 0x32;
            return;
        case 1:
            sub_0202CB34();
            p->f5a = 0;
            return;
        }
        return;
    }
    case 0x1e:
        p->f58++;
        return;
    case 0x32:
        if (sub_020D9A90() == 1) {
            return;
        }
        *p->f24 = 1;
        sub_020D9A84((s32)p->f24, 4, 2);
        sub_0202C1A8(0x65, 1, 0xa, 8, 0xa, 2);
        p->f5a++;
        return;
    case 0x33:
        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->f5a = 0x2328;
            return;
        }
        if (sub_020D9A90() == 1) {
            return;
        }
        p->f5a++;
        return;
    case 0x34:
        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->f5a = 0x2328;
            return;
        }
        if (p->f28[1] == -1 || (sub_02080ABC() & 2)) {
            sub_0202CB34();
            p->f5a = 0x5a;
            return;
        }
        if (*p->f20 != 1) {
            return;
        }
        sub_0202C1A8(0x67, 1, 0xa, 8, 0xa, 2);
        p->f5a++;
        p->f5c = 0;
        return;
    case 0x35: {
        s16 t = p->f5c;

        p->f5c = t + 1;
        if (t <= 0x3c) {
            return;
        }
        p->f5c = 0;
        p->f5a++;
        return;
    }
    case 0x36:
        sub_0203DB84(0, sub_020304EC((s32)p->f28));
        sub_0202C1A8(0x7b, 1, 0xa, 8, 0xa, 2);
        p->f5c = 0;
        p->f5a++;
        return;
    case 0x37: {
        s16 t = p->f5c;

        p->f5c = t + 1;
        if (t <= 0xb4) {
            return;
        }
        p->f5c = 0;
        p->f5a = 0x3c;
        return;
    }
    case 0x3c:
        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->f5a = 0x2328;
            return;
        }
        if (sub_020D9A90() == 1) {
            return;
        }
        *p->f24 = 2;
        sub_020D9A84((s32)p->f24, 4, 2);
        p->f5a++;
        p->f5c = 0;
        return;
    case 0x3d: {
        s16 t;

        if (*p->f20 == 2) {
            p->f5a = 0x46;
            return;
        }
        t = p->f5c;
        p->f5c = t + 1;
        if (t < 0x1e) {
            return;
        }
        p->f5a = 0x5a;
        p->f5c = 0;
        return;
    }
    case 0x46:
        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->f5a = 0x2328;
            return;
        }
        {
            s32 *a;

            a = sub_02032AE4(p->f28[0x4a]);
            sub_020075BC((s32)a, sub_020D9C24() + 4, 0x164);
            *(s32 *)(sub_020D9C24() + 4) = 0;
            a = p->f28;
            sub_020075BC((s32)a, sub_020D9C24() + 0x168, 0x164);
        }
        *(s32 *)(sub_020D9C24() + 0x168) = 0;
        *(s32 *)sub_020D9C24() = 1;
        sub_022A6954(sub_02032AE4(p->f48), p->f28);
        p->f58 += 2;
        p->f5c = 0;
        p->f5a = 0;
        return;
    case 0x5a:
        if (sub_020D9A90() == 1) {
            return;
        }
        *p->f24 = 0;
        sub_020D9A84((s32)p->f24, 4, 2);
        sub_0202C1A8(0x70, 1, 0xa, 8, 0xa, 2);
        p->f5a++;
        return;
    case 0x5b:
        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->f5a = 0x2328;
            return;
        }
        if (sub_020D9A90() == 1) {
            return;
        }
        if (!(sub_02080ABC() & 1)) {
            if (sub_0208114C() == 0) {
                return;
            }
        }
        sub_0202CB34();
        p->f5a++;
        return;
    case 0x5c:
        p->f5a = 0;
        return;
    case 0x2328:
        sub_020E92E4();
        sub_02286090();
        sub_0202CB34();
        if (sub_020D9A54() == 1) {
            p->f5a = 0x270f;
            return;
        }
        p->f5a = 0x2332;
        return;
    case 0x2332:
        sub_0202C1EC(sub_0203DF14(0x42), 1, 8, 0xa, 2);
        p->f5a = 0x233c;
        return;
    case 0x233c:
        if (sub_0202CBC4() == -1) {
            return;
        }
        sub_0202CB34();
        p->f5a = 0x270f;
        return;
    case 0x270f:
        p->f58 += 9;
        break;
    }
}
