#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x1c]; u32 f1c; u8 pad20[4]; u8 f24; u8 f25; u8 pad26[0x32]; s8 f58; u8 a59[3]; s32 f5c; } S0228A774;
extern s32 g_02298ae0;
extern S0228A774 *sub_0208245c(void);
extern void sub_020cf6bc(void);
extern void sub_0204f99c(u8);
extern void sub_0204f4a4(void);
extern void sub_0204a8e0(u8, s32, s32, s32, s32, s32);
extern void sub_0204a984(u8, s32, s32, s32, s32, s32);
extern void sub_0204f208(s32);
extern void sub_0204f25c(s32);

void func_ov06_0228A774(void)
{
    S0228A774 *o = sub_0208245c();
    s32 i;
    if (o->f5c >= 0) {
        sub_020cf6bc();
    }
    for (i = 0; i < 3; i++) {
        if (o->a59[i] != 0xff) {
            sub_0204f99c(o->a59[i]);
            o->a59[i] = 0xff;
        }
    }
    if (o->f58 >= 0) {
        sub_0204f4a4();
        o->f58 = -1;
    }
    if ((o->f1c & 1) != 0) {
        sub_0204a8e0(o->f24, 0, 0, 0x20, 0x18, 0);
        sub_0204a8e0(o->f25, 0, 0, 0x20, 0x18, 0);
    } else {
        sub_0204a984(o->f24, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(o->f25, 0, 0, 0x20, 0x18, 0);
    }
    if ((o->f1c & 1) != 0) {
        sub_0204f208(1);
        sub_0204f208(4);
        sub_0204f208(5);
    } else {
        sub_0204f25c(1);
        sub_0204f25c(4);
        sub_0204f25c(5);
    }
    g_02298ae0 = 0;
}
