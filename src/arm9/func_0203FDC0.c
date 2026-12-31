#include "types.h"
#include "arm9_d.h"

extern s16 sub_02049800(s32);
extern s32 sub_0202eafc(s16);
extern s32 sub_0203e908(s32);
extern u16 sub_020307b4(s32);
extern void sub_0206143c(u16, s32, s32, u16, s32);
extern u8 *func_arm9_02062370(s32);
extern void sub_02062a64(u8 *, u8);
extern void func_arm9_02061B58(s32, s32);
extern u16 g_arm9_02217346[];

/* warp area, tile coordinates */
typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u16 dirs;
} Area0203FDC0;

extern Area0203FDC0 g_arm9_02217394[];

void func_arm9_0203FDC0(s32 param)
{
    s16 a;
    s16 b;
    u16 id;
    u16 m;
    u16 fl;
    u8 *obj;

    a = sub_02049800(param);
    b = sub_02049800(param);
    if (sub_0202eafc(0xc1d) != 0) {
        return;
    }
    id = sub_0203e908(-0x7ff3);
    g_arm9_02217346[0] = id;
    if (a == -1 && b == -1) {
        s16 w = (g_arm9_02217394[id].x1 - g_arm9_02217394[id].x0) * 8;
        s16 h = (g_arm9_02217394[id].y1 - g_arm9_02217394[id].y0) * 8;

        a = g_arm9_02217394[id].x0 * 8 + w;
        b = g_arm9_02217394[id].y0 * 8 + h;
    }
    sub_0206143c(sub_020307b4(0), a, b, 0, 0);
    obj = func_arm9_02062370(0);
    m = 0;
    fl = g_arm9_02217394[id].dirs;
    if (fl & 1) {
        m |= 4;
    }
    if (fl & 4) {
        m |= 1;
    }
    if (fl & 2) {
        m |= 8;
    }
    if (fl & 8) {
        m |= 2;
    }
    if (m != 0) {
        sub_02062a64(obj, m);
    }
    func_arm9_02061B58(0, 0x2110);
}


