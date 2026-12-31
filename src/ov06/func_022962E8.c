#include "types.h"

extern u8 g_02135a50[];
extern u8 g_021393dc[];

typedef struct Big022962E8 {
    u8 pad[0x1c];
    s32 state;
    s32 a;
    s32 b;
} Big022962E8;

void *sub_02296218(void *);
s32 *sub_020cd158(s32);
s32 sub_020cccd4(s32);
void sub_0204bfa4(u8);
void func_ov06_0228A2D4(s32, s32, s32);
void func_ov06_0228A3CC(s32, void *, s32, s32);
void func_ov06_0228A3A0(s32, s32);
s32 func_ov06_0228A384(void);
void *sub_0208245c(void);
void sub_020823d8(void *);
void sub_0228bbe0(s32, s32);
void sub_0228bc7c(void *, void *, void *);
void sub_0228bcc0(s32, s32);
s32 sub_0228bd68(void);
s32 sub_0228bcdc(void);
void sub_0228bcec(s32);
s32 sub_0228bd4c(s32);

void func_ov06_022962E8(void *a)
{
    Big022962E8 *p;
    s32 state;
    s32 flag;
    s32 r;

    p = (Big022962E8 *)sub_02296218(a);
    state = p->state;
    flag = 0;
    switch (state) {
    case 0:
        sub_0228bbe0(0x1a, 3);
        sub_0228bc7c(sub_020cd158(p->a), g_02135a50, g_021393dc);
        p->state = 5;
        return;
    case 5:
        func_ov06_0228A2D4(1, 1, flag);
        func_ov06_0228A3CC(flag, sub_020cd158(p->a), (s32)g_02135a50, (s32)g_021393dc);
        p->state = 10;
        return;
    case 10:
        r = sub_0228bd68();
        if (r == 1) {
            if (p->b > 1) {
                p->a = (p->a + p->b - 1) % p->b;
            }
            sub_0204bfa4(0);
            flag = 1;
            sub_0228bc7c(sub_020cd158(p->a), g_02135a50, g_021393dc);
            sub_0228bcc0(p->a + 1, p->b);
        } else if (r == 2) {
            if (p->b > 1) {
                p->a = (p->a + p->b + 1) % p->b;
            }
            sub_0204bfa4(0);
            sub_0228bc7c(sub_020cd158(p->a), g_02135a50, g_021393dc);
            sub_0228bcc0(p->a + 1, p->b);
            flag = 1;
        } else if (r == 3) {
            sub_0204bfa4(3);
            p->state = 0x14;
        }
        if (sub_020cccd4(3) != 0 && flag == 0) {
            return;
        }
        flag = sub_0228bcdc();
        func_ov06_0228A3CC(flag, sub_020cd158(p->a), (s32)g_02135a50, (s32)g_021393dc);
        return;
    case 20:
        func_ov06_0228A3A0(1, flag);
        p->state = 0x1e;
        return;
    case 30:
        sub_0228bcec(state);
        p->state = 0x28;
        return;
    case 40:
        r = func_ov06_0228A384();
        if (r == 0) {
            return;
        }
        if (sub_0228bd4c(r) == 0) {
            return;
        }
        sub_020823d8(sub_0208245c());
        return;
    }
}
