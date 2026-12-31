#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 f1c;
} O020E3EA0;

extern void sub_020e2814(void);
extern s32 sub_020e28a4(void);
extern s32 g_arm9_021FA8B8[];

void func_arm9_020E3EA0(void)
{
    O020E3EA0 *o = (O020E3EA0 *)sub_0208245c();
    switch (o->f1c) {
    case 0:
        sub_020e2814();
        o->f1c = 10;
        break;
    case 10:
        if (sub_020e28a4() != 0) {
            o->f1c = 20;
        }
        break;
    case 20:
        sub_0202de40();
        sub_0202de5c();
        sub_020823e8(g_arm9_021FA8B8[2]);
        g_arm9_021FA8B8[2] = 0;
        break;
    }
}
