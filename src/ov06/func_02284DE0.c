#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x30]; u8 f30; u8 pad31; u16 f32; u16 f34; u16 f36; s32 f38; u8 pad3c[0xc]; s8 f48; } Obj02284DE0;
extern void sub_0207ad14(u16);
extern void sub_0203d1c0(s32);
extern void sub_0204f99c(u8);
extern void sub_0204f384(s8);

void func_ov06_02284DE0(Obj02284DE0 *o)
{
    if (o->f36 != 0xFFFF) {
        sub_0207ad14(o->f36);
    }
    if (o->f34 != 0xFFFF) {
        sub_0207ad14(o->f34);
    }
    if (o->f32 != 0xFFFF) {
        sub_0207ad14(o->f32);
    }
    if (o->f38 != 0) {
        sub_0203d1c0(o->f38);
    }
    if (o->f30 != 0xFF) {
        sub_0204f99c(o->f30);
    }
    if (o->f48 != -1) {
        sub_0204f384(o->f48);
    }
}
