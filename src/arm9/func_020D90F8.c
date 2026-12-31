#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    s32 pad14;
    s32 pad18;
    s32 w1c;
} O020D90F8;

extern void sub_020d92f8(void);
extern void sub_020d92c0(void);
extern void sub_020d915c(O020D90F8 *);
extern s32 g_arm9_021F8190[];

void func_arm9_020D90F8(void)
{
    O020D90F8 *o = (O020D90F8 *)sub_02082320((char *)sub_020d92f8, 0x110);
    o->f10 = sub_020d92c0;
    o->w1c = 0;
    sub_020d915c(o);
    g_arm9_021F8190[0] = sub_020824b8((u8 *)o);
}
