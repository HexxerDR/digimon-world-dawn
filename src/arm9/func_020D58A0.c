#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    long long d20;
} S20D58A0;

extern s32 g_arm9_021F8164[];
extern S20D58A0 *sub_0208245c(void);
extern void sub_020d2ee8(s32, s32, s32);
extern void sub_020cc960(s32, s32, s32);
extern void func_arm9_0204BECC(s32);
extern s32 sub_020ccba0(s32);
extern s32 sub_0203df14(u16);
extern void sub_0202c1ec(s32, s16, s8, s8, u16);
extern s16 *sub_0204a05c(u32);
extern u16 *sub_0203d88c(long long, s32, s32, s32);
extern void sub_0203DB84(s16, s16 *);
extern s32 sub_0202cbc4(void);
extern void sub_0202cb34(void);
extern void sub_020cca80(s32, s32, s32);
extern void func_arm9_0204BF00(void);
extern void sub_020d2f58(void);
extern s32 sub_020d2f78(void);
extern s32 sub_0204bf88(void);
extern void sub_020823e8(s32);

void func_arm9_020D58A0(void)
{
    S20D58A0 *o = sub_0208245c();
    s16 *buf;
    u16 *q;

    switch (o->w1c) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        func_arm9_0204BECC(0x1c);
        o->w1c = 10;
        break;
    case 10:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        if (o->d20 == 0) {
            sub_0202c1ec(sub_0203df14(0), 0, 2, 0, 0x806);
        } else {
            buf = sub_0204a05c(0x1a);
            q = sub_0203d88c(o->d20, 0xc, (s32)buf, 1);
            *q = 0xffff;
            sub_0203DB84(0, buf);
            sub_0202c1ec(sub_0203df14(1), 0, 2, 0, 6);
        }
        o->w1c = 20;
        break;
    case 20:
        if (sub_0202cbc4() == -1) return;
        sub_0202cb34();
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->w1c = 30;
        break;
    case 30:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        func_arm9_0204BF00();
        sub_020d2f58();
        o->w1c = 40;
        break;
    case 40:
        if (sub_020d2f78() == 0) return;
        if (sub_0204bf88() != -1) return;
        sub_020823e8(g_arm9_021F8164[0]);
        break;
    }
}
