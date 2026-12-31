#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x250]; u32 f250; } G021357C8;
typedef struct { u8 pad0[0x7a]; u16 f7a; u16 f7c; } Obj02287498;
extern G021357C8 g_021357c8;
extern s32 sub_0202eafc(s16);
extern void sub_0202ea98(s32);
extern void sub_0202ea00(s32);

s32 func_ov06_02287498(Obj02287498 *o)
{
    u32 v, d, q;
    if (g_021357c8.f250 > o->f7a) {
        return 1;
    }
    if (sub_0202eafc(0xc4a) == 0) {
        g_021357c8.f250 = g_021357c8.f250 + 1;
    } else {
        v = g_021357c8.f250;
        g_021357c8.f250 = v + 0xf00;
        d = o->f7c;
        q = (v + 0xf00) / d;
        if (q > v / d) {
            g_021357c8.f250 = d * q;
        }
    }
    sub_0202ea98(0xc4a);
    d = o->f7c;
    v = g_021357c8.f250;
    if (v % d == 0) {
        g_021357c8.f250 = d * (v / d);
        sub_0202ea00(0xbb8);
    }
    return 0;
}
