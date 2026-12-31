#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    s32 mode;
} O020E2510;

extern O020E2510 *sub_0208245c(void);
extern void sub_020d2ee8(s32, s32, s32);
extern void sub_020cc960(s32, s32, s32);
extern s32 sub_020ccba0(s32);
extern void sub_020d3ab4(u16, s32);
extern s32 sub_020d3ae4(s32);
extern void sub_020d3b34(void);
extern void sub_020cca80(s32, s32, s32);
extern void sub_020d2f58(void);
extern s32 sub_020d2f78(void);
extern void sub_0204F25C(s32);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_020d9a2c(void);
extern void sub_020823e8(s32);
extern s32 g_arm9_021FA8AC[];

void func_arm9_020E2510(void)
{
    O020E2510 *o;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 10;
        return;
    case 10:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (o->mode == 0) {
            sub_020d3ab4(0x43, -1);
        } else {
            sub_020d3ab4(0x44, -1);
        }
        o->state = 20;
        return;
    case 20:
        if (sub_020d3ae4(0) == -1) {
            return;
        }
        sub_020d3b34();
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 30;
        return;
    case 30:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020d2f58();
        o->state = 40;
        return;
    case 40:
        if (sub_020d2f78() == 0) {
            return;
        }
        sub_0204F25C(2);
        sub_0202de40();
        sub_0202de5c();
        sub_020d9a2c();
        sub_020823e8(g_arm9_021FA8AC[1]);
        g_arm9_021FA8AC[1] = 0;
        return;
    }
}
