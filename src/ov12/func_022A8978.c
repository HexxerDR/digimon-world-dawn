#include "types.h"

typedef struct Ov12BigObj2 {
    u8 pad_00[0x20];
    s32 *a20;
    s32 *a24;
    s32 *a28;
    s32 *a2c;
    s32 *a30;
    u8 pad_34[0x48 - 0x34];
    s32 a48;
    u8 pad_4c[0x58 - 0x4c];
    u16 f58;
    u16 state;
    s16 cnt;
} Ov12BigObj2;

s32 sub_020D99EC(void);
s32 sub_02032AE4(s32);
void sub_020075BC(s32, s32, s32);
void sub_02285088(s32 *, s32, s32);
void sub_020D9A2C(void);
s32 sub_020D9A90(void);
void sub_020D9A84(s32, s32, s32);
void sub_022A6B40(s32 *);
void sub_022A6D28(s32 *);
void sub_02286090(void);
s32 sub_020304EC(s32);
void sub_0203DB84(s16, s32);
void sub_0202C1A8(s32, s32, s32, s32, s32, u16);
void sub_0202CB34(void);
s32 sub_0202CBC4(void);
u32 sub_02080ABC(void);
void sub_020E92E4(void);
s32 sub_020D9A54(void);
s32 sub_0203DF14(u16);
void sub_0202C1EC(s32, s16, s8, s8, u16);
void sub_022A66D4(s32, s32);
s32 sub_0208114C(void);

void func_ov12_022A8978(Ov12BigObj2 *p)
{
    s32 r;
    s32 v;
    s32 *q;
    s16 t;

    r = sub_020D99EC();
    switch (p->state) {
    case 0:
        q = (s32 *)sub_02032AE4(p->a48);
        sub_020075BC((s32)q, (s32)p->a2c, 0x164);
        p->a2c[0] = 0;
        v = q[0];
        p->a2c[74] = v;
        sub_02285088(p->a2c, 10, 0);
        p->state++;
        return;
    case 1:
        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->state = 0x2328;
            return;
        }
        if (sub_020D9A90() == 1) {
            return;
        }
        sub_020D9A84((s32)p->a30, 0x164, 1);
        p->state++;
        return;
    case 2:
        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->state = 0x2328;
            return;
        }
        v = (sub_020D9A90() == 0);
        if (v == 1) {
            return;
        }
        sub_022A6B40((s32 *)p);
        p->state = 10;
        return;
    case 10:
        if (r == 0) {
            return;
        }
        if (r & 1) {
            sub_020D9A2C();
        }
        sub_022A6D28((s32 *)p);
        p->state = 0x2328;
        return;
    case 11:
        p->state = 0x14;
        return;
    case 12:
        sub_02286090();
        p->state = 0x1e;
        return;
    case 20:
        sub_02286090();
        p->state++;
        return;
    case 21:
        sub_0203DB84(0, sub_020304EC((s32)p->a30));
        sub_0203DB84(1, sub_020304EC((s32)p->a28));
        sub_0202C1A8(0x64, 1, 10, 8, 10, 0);
        p->state++;
        return;
    case 22:
        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->state = 0x2328;
            return;
        }
        if (p->a28[1] == -1) {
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
    case 30:
        p->f58++;
        return;
    case 50:
        if (sub_020D9A90() == 1) {
            return;
        }
        p->a24[0] = 1;
        sub_020D9A84((s32)p->a24, 4, 2);
        sub_0202C1A8(0x65, 1, 10, 8, 10, 2);
        p->state++;
        return;
    case 51:
        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->state = 0x2328;
            return;
        }
        if (sub_020D9A90() == 1) {
            return;
        }
        p->state++;
        return;
    case 52:
        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->state = 0x2328;
            return;
        }
        if (p->a28[1] == -1 || (sub_02080ABC() & 2)) {
            sub_0202CB34();
            p->state = 0x5a;
            return;
        }
        if (p->a20[0] != 1) {
            return;
        }
        sub_0202C1A8(0x67, 1, 10, 8, 10, 2);
        p->state++;
        p->cnt = 0;
        return;
    case 53:
        t = p->cnt;
        p->cnt = t + 1;
        if (t <= 0x3c) {
            return;
        }
        p->state = 0x3c;
        p->cnt = 0;
        return;
    case 60:
        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->state = 0x2328;
            return;
        }
        if (sub_020D9A90() == 1) {
            return;
        }
        p->a24[0] = 2;
        sub_020D9A84((s32)p->a24, 4, 2);
        p->state++;
        p->cnt = 0;
        return;
    case 61:
        if (p->a20[0] == 2) {
            p->state = 0x46;
            return;
        }
        t = p->cnt;
        p->cnt = t + 1;
        if (t < 0x1e) {
            return;
        }
        p->state = 0x5a;
        p->cnt = 0;
        return;
    case 70:
        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->state = 0x2328;
            return;
        }
        sub_022A66D4(sub_02032AE4(p->a48), (s32)p->a28);
        sub_0202CB34();
        p->f58 += 2;
        p->cnt = 0;
        p->state = 0;
        return;
    case 90:
        if (sub_020D9A90() == 1) {
            return;
        }
        p->a24[0] = 0;
        sub_020D9A84((s32)p->a24, 4, 2);
        sub_0202C1A8(0x66, 1, 10, 8, 10, 2);
        p->state++;
        return;
    case 91:
        if (r != 0) {
            if (r & 1) {
                sub_020D9A2C();
            }
            p->state = 0x2328;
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
        p->state++;
        return;
    case 92:
        p->state = 0;
        return;
    case 0x2328:
        sub_020E92E4();
        sub_02286090();
        sub_0202CB34();
        if (sub_020D9A54() == 1) {
            p->state = 0x270f;
            return;
        }
        p->state = 0x2332;
        return;
    case 0x2332:
        v = sub_0203DF14(0x42);
        sub_0202C1EC(v, 1, 8, 10, 2);
        p->state = 0x233c;
        return;
    case 0x233c:
        if (sub_0202CBC4() == -1) {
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
