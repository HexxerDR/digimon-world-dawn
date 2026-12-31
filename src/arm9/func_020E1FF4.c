#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
} O020E1FF4;

extern void sub_0204becc_r(s32);
extern void sub_022a51b4(s32);
extern s32 func_022A5998(void);
extern void sub_020823e8(s32);
extern s32 g_arm9_021FA8A0[];

void func_arm9_020E1FF4(void)
{
    O020E1FF4 *o = (O020E1FF4 *)sub_0208245c();

    switch (o->w1c) {
    case 0:
        sub_0204becc_r(0x20);
        sub_022a51b4(2);
        o->w1c = 10;
        break;
    case 10:
        if (func_022A5998() != 0) {
            o->w1c = 20;
        }
        break;
    case 20:
        sub_0202de40();
        sub_0202de5c();
        sub_020823e8(g_arm9_021FA8A0[2]);
        g_arm9_021FA8A0[2] = 0;
        break;
    }
}
