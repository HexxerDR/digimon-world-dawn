#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad[0x30]; u8 mode; } Obj0228CE1C;
extern s32 g_02298ae8;
extern Obj0228CE1C *sub_02082478(void);
extern void sub_0228cb8c(void);
extern void sub_0228e3d4(Obj0228CE1C *);
extern void sub_0228cb04(void);

void func_ov06_0228CE1C(void)
{
    Obj0228CE1C *o;
    u8 m;
    if (g_02298ae8 == 0) {
        return;
    }
    o = sub_02082478();
    m = o->mode;
    if (m == 2) {
        sub_0228cb8c();
    }
    sub_0228e3d4(o);
    if (m != 2) {
        return;
    }
    sub_0228cb04();
}
