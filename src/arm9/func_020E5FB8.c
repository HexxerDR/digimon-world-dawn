#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    u8 pad14[0x14];
    s32 w28;
    s32 w2c;
    u8 b30;
    u8 pad31;
    u16 h32;
    u16 h34;
    u16 pad36;
    s32 w38;
    s32 w3c;
    u8 b40;
} O020E5FB8;

extern void sub_020e63e4(void);
extern void sub_020e62f8(void);
extern s32 func_arm9_020CC8C4(void);
extern void sub_020e609c(void *);
extern u16 g_arm9_0212FA28[];
extern s32 g_arm9_021FA8D0;

void func_arm9_020E5FB8(void)
{
    O020E5FB8 *o = (O020E5FB8 *)sub_02082320((char *)sub_020e63e4, 0x110);
    o->f10 = sub_020e62f8;
    o->w28 = 0;
    o->w2c = 0;
    o->b30 = 0xff;
    o->h32 = 0;
    o->h34 = 0;
    o->w38 = 0;
    o->w3c = 0;
    o->b40 = 0xff;
    if (func_arm9_020CC8C4() == 1) {
        g_arm9_0212FA28[0] = 1;
    } else {
        g_arm9_0212FA28[0] = 0;
    }
    sub_020e609c(o);
    g_arm9_021FA8D0 = sub_020824b8((u8 *)o);
}
