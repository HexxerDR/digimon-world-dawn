#include "types.h"

typedef struct {
    u8 pad00[0x20];
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    u8 pad34[0x14];
    s32 f48;
    u8 pad4c[0xc];
    u16 f58;
    u16 state;
    s16 f5c;
} Big22;

extern s32 sub_020d99ec(void);
extern void sub_020d9a2c(void);
extern s32 sub_020d9a90(void);
extern void sub_020d9a84(s32, s32, s32);
extern s32 sub_02032AE4(s32);
extern void sub_020075BC(s32, s32, s32);
extern void sub_02285088(s32 *, s32, s32);
extern void sub_022A6B40(s32 *);
extern void sub_022A6D28(s32 *);
extern void sub_02286090(void);
extern s32 sub_020304EC(s32);
extern void sub_0203DB84(s16, s32);
extern void sub_0202C1A8(s32, s32, s32, s32, s32, u16);
extern void sub_0202CB34(void);
extern s32 sub_0202CBC4(void);
extern u32 sub_02080ABC(void);
extern s32 sub_0205B340(void);
extern void sub_022A68E4(s32, s32);
extern s32 sub_0208114C(void);
extern void sub_020E92E4(void);
extern s32 sub_020D9A54(void);
extern s32 sub_0203DF14(u16);
extern void sub_0202C1EC(s32, s16, s8, s8, u16);

void func_ov12_022A9164(Big22 *p)
{
    s32 v;
    s32 r5;
    s32 x;
    s16 c;

    v = sub_020d99ec();
    switch (p->state) {
    case 0:
        r5 = sub_02032AE4(p->f48);
        sub_020075BC(r5, p->f2c, 0x164);
        ((s32 *)p->f2c)[0] = 0;
        ((s32 *)p->f2c)[0x4a] = *(s32 *)r5;
        sub_02285088((s32 *)p->f2c, 0xa, 0);
        p->state++;
        return;
    case 1:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        sub_020d9a84(p->f30, 0x164, 1);
        p->state++;
        return;
    case 2:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        x = (sub_020d9a90() == 0);
        if (x == 1) {
            return;
        }
        sub_022A6B40((s32 *)p);
        p->state = 0xa;
        return;
    case 0xa:
        if (v == 0) {
            return;
        }
        if (v & 1) {
            sub_020d9a2c();
        }
        sub_022A6D28((s32 *)p);
        p->state = 0x2328;
        return;
    case 0xb:
        p->state = 0x14;
        return;
    case 0xc:
        sub_02286090();
        p->state = 0x1e;
        return;
    case 0x14:
        sub_02286090();
        p->state++;
        return;
    case 0x15:
        sub_0203DB84(0, sub_020304EC(p->f30));
        sub_0202C1A8(0x6e, 1, 10, 8, 10, 0);
        p->state++;
        return;
    case 0x16:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (((s32 *)p->f28)[1] == -1) {
            sub_0202CB34();
            p->state = 0;
        }
        switch (sub_0202CBC4()) {
        case 0:
            sub_0202CB34();
            p->state = 0x32;
            return;
        case 1:
            sub_0202CB34();
            p->state = 0;
            return;
        }
        return;
    case 0x1e:
        p->f58++;
        return;
    case 0x32:
        if (sub_020d9a90() == 1) {
            return;
        }
        ((s32 *)p->f24)[0] = 1;
        sub_020d9a84(p->f24, 4, 2);
        sub_0202C1A8(0x6f, 1, 10, 8, 10, 2);
        p->state++;
        return;
    case 0x33:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        } else {
            if (sub_020d9a90() == 1) {
                return;
            }
            p->state++;
            return;
        }
    case 0x34:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (((s32 *)p->f28)[1] == -1 || (sub_02080ABC() & 2) != 0) {
            sub_0202CB34();
            p->state = 0x5a;
            return;
        }
        if (((s32 *)p->f20)[0] != 1) {
            return;
        }
        sub_0202C1A8(0x67, 1, 10, 8, 10, 2);
        p->state++;
        p->f5c = 0;
        return;
    case 0x35:
        c = p->f5c;
        p->f5c = c + 1;
        if (c <= 0x3c) {
            return;
        }
        p->f5c = 0;
        p->state++;
        return;
    case 0x36:
        sub_0203DB84(0, sub_020304EC(p->f30));
        sub_0203DB84(1, sub_0205B340());
        sub_0202C1A8(0x72, 1, 10, 8, 10, 2);
        p->f5c = 0;
        p->state++;
        return;
    case 0x37:
        c = p->f5c;
        p->f5c = c + 1;
        if (c <= 0xb4) {
            return;
        }
        p->f5c = 0;
        p->state = 0x3c;
        return;
    case 0x3c:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        ((s32 *)p->f24)[0] = 2;
        sub_020d9a84(p->f24, 4, 2);
        p->state++;
        p->f5c = 0;
        return;
    case 0x3d:
        if (((s32 *)p->f20)[0] == 2) {
            p->state = 0x46;
            return;
        }
        c = p->f5c;
        p->f5c = c + 1;
        if (c < 0x1e) {
            return;
        }
        p->state = 0x5a;
        p->f5c = 0;
        return;
    case 0x46:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        x = sub_02032AE4(p->f48);
        sub_022A68E4(x, p->f28);
        p->f58 += 2;
        p->f5c = 0;
        p->state = 0;
        return;
    case 0x5a:
        if (sub_020d9a90() == 1) {
            return;
        }
        ((s32 *)p->f24)[0] = 0;
        sub_020d9a84(p->f24, 4, 2);
        sub_0202C1A8(0x70, 1, 10, 8, 10, 2);
        p->state++;
        return;
    case 0x5b:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        if ((sub_02080ABC() & 1) == 0) {
            if (sub_0208114C() == 0) {
                return;
            }
        }
        sub_0202CB34();
        p->state++;
        return;
    case 0x5c:
        p->state = 0;
        return;
    case 0x2328:
        sub_020E92E4();
        sub_02286090();
        sub_0202CB34();
        x = sub_020D9A54();
        if (x == 1) {
            p->state = 0x270f;
            return;
        }
        p->state = 0x2332;
        return;
    case 0x2332:
        x = sub_0203DF14(0x42);
        sub_0202C1EC(x, 1, 8, 10, 2);
        p->state = 0x233c;
        return;
    case 0x233c:
        x = sub_0202CBC4();
        if (x == -1) {
            return;
        }
        sub_0202CB34();
        p->state = 0x270f;
        return;
    case 0x270f:
        p->f58 += 9;
        break;
    }
}
