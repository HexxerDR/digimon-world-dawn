#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x34]; u8 f34; u8 f35; s8 f36; u8 f37; s8 f38; u8 f39; u8 f3a; u8 pad3b; s32 f3c; } Obj022911A4;
extern void *g_02298b48;
extern Obj022911A4 *sub_0208245c(void);
extern void sub_020cf6bc(s32);
extern void sub_0204f99c(u8);
extern void sub_0204f4a4(s8);
extern void sub_0204a984(u8, s32, s32, s32, s32, s32);
extern void sub_02292380(Obj022911A4 *);

void func_ov06_022911A4(void)
{
    Obj022911A4 *o = sub_0208245c();
    if (o->f3c >= 0) {
        sub_020cf6bc(o->f3c);
    }
    if (o->f37 != 0xff) {
        sub_0204f99c(o->f37);
        o->f37 = 0xff;
    }
    if (o->f36 >= 0) {
        sub_0204f4a4(o->f36);
        o->f36 = -1;
    }
    if (o->f39 != 0xff) {
        sub_0204f99c(o->f39);
        o->f39 = 0xff;
    }
    if (o->f3a != 0xff) {
        sub_0204f99c(o->f3a);
        o->f3a = 0xff;
    }
    if (o->f38 >= 0) {
        sub_0204f4a4(o->f38);
        o->f38 = -1;
    }
    sub_0204a984(o->f34, 0, 0, 0x20, 0x18, 0);
    sub_0204a984(o->f35, 0, 0, 0x20, 0x18, 0);
    sub_02292380(o);
    g_02298b48 = 0;
}
