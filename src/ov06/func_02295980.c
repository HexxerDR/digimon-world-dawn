#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x30]; s8 f30; u8 f31; u8 pad32[2]; s32 f34; s32 f38; } Obj02295980;
extern void *g_02298b60;
extern Obj02295980 *sub_0208245c(void);
extern void sub_0204d044(s32);
extern void sub_020cf6bc(s32);
extern void sub_0204f99c(u8);
extern void sub_0204f384(s8);
extern void sub_0204e864(u8 *, u8 *);
extern void sub_0204a984(u8, s32, s32, s32, s32, s32);

void func_ov06_02295980(void)
{
    u8 a[2];
    Obj02295980 *o = sub_0208245c();
    if (o->f38 >= 0) {
        sub_0204d044(o->f38);
        o->f38 = -1;
    }
    if (o->f34 >= 0) {
        sub_020cf6bc(o->f34);
        o->f34 = -1;
    }
    if (o->f31 != 0xff) {
        sub_0204f99c(o->f31);
        o->f31 = 0xff;
    }
    if (o->f30 >= 0) {
        sub_0204f384(o->f30);
        o->f30 = -1;
    }
    sub_0204e864(&a[1], &a[0]);
    sub_0204a984(a[1], 0, 0, 0x20, 0x18, 0);
    sub_0204a984(a[0], 0, 0, 0x20, 0x18, 0);
    g_02298b60 = 0;
}
