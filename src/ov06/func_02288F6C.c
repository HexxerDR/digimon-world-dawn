#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x30]; u8 f30; u8 f31; u8 pad32[6]; s8 f38; u8 f39; u8 pad3a[2]; s32 f3c; } Obj02288F6C;
extern void *g_02298a60;
extern Obj02288F6C *sub_0208245c(void);
extern void sub_020cf6bc(void);
extern void sub_0204f99c(u8);
extern void sub_0204f4a4(void);
extern void sub_0204a984(u8, s32, s32, s32, s32, s32);
extern void sub_02289ba8(Obj02288F6C *);

void func_ov06_02288F6C(void)
{
    Obj02288F6C *o = sub_0208245c();
    if (o->f3c >= 0) {
        sub_020cf6bc();
    }
    if (o->f39 != 0xFF) {
        sub_0204f99c(o->f39);
        o->f39 = 0xFF;
    }
    if (o->f38 >= 0) {
        sub_0204f4a4();
        o->f38 = -1;
    }
    sub_0204a984(o->f30, 0, 0, 0x20, 0x18, 0);
    sub_0204a984(o->f31, 0, 0, 0x20, 0x18, 0);
    sub_02289ba8(o);
    g_02298a60 = 0;
}
