#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x250]; u32 f250; } G021357C8;
typedef struct { u8 pad0[0x4a]; u16 a[8]; u16 b[8]; u16 c[8]; u8 pad7a[2]; u16 f7c; } Obj02287574;
extern G021357C8 g_021357c8;
extern void sub_0200745c(void *, void *, s32);
extern void sub_0204cba0(u16, u16, void *);

void func_ov06_02287574(Obj02287574 *o)
{
    s32 n = g_021357c8.f250 / o->f7c;
    if (n >= 8) {
        n = 8;
    } else if (n <= 0) {
        n = 0;
    }
    sub_0200745c(o->a, o->c, 0x10);
    sub_0200745c(o->b, o->c, n << 1);
    sub_0204cba0(0x88, 8, o->c);
}
