#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x20]; s8 f20; u8 f21; u8 pad22[2]; s32 f24; s32 f28; } Obj022954FC;
extern void *g_02298b5c;
extern Obj022954FC *sub_0208245c(void);
extern void sub_0207ac54(s32);
extern void sub_0204f99c(u8);
extern void sub_0204f384(s8);
extern void sub_0204e864(u8 *, u8 *);
extern void sub_0204a984(u8, s32, s32, s32, s32, s32);

void func_ov06_022954FC(void)
{
    u8 a[2];
    Obj022954FC *o = sub_0208245c();
    if (o->f24 >= 0) {
        sub_0207ac54(o->f24);
        o->f24 = -1;
    }
    if (o->f28 >= 0) {
        sub_0207ac54(o->f28);
        o->f28 = -1;
    }
    if (o->f21 != 0xff) {
        sub_0204f99c(o->f21);
        o->f21 = 0xff;
    }
    if (o->f20 >= 0) {
        sub_0204f384(o->f20);
        o->f20 = -1;
    }
    sub_0204e864(&a[1], &a[0]);
    sub_0204a984(a[1], 0, 0, 0x20, 0x18, 0);
    sub_0204a984(a[0], 0, 0, 0x20, 0x18, 0);
    g_02298b5c = 0;
}
