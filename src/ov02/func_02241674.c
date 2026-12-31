#include "types.h"
#include "ov02_b.h"

void func_ov02_02241674(void) {
    Split32 x;
    Split32 y;
    Split32 dx;
    Split32 dy;
    if (g_Battle->unk6FF8 == 0) {
        return;
    }
    x.w = data_ov02_0218A870.unk0.w + g_Battle->unk6FF0;
    y.w = data_ov02_0218A870.unk8.w + g_Battle->unk6FF4;
    if (x.h.hi < 0 || g_Battle->unk4860 < x.h.hi) {
        dx.w = 0;
    } else {
        dx.w = g_Battle->unk6FF0;
    }
    if (y.h.hi < 0 || g_Battle->unk4862 < y.h.hi) {
        dy.w = 0;
    } else {
        dy.w = g_Battle->unk6FF4;
    }
    func_ov02_022516DC(dx, dy);
    g_Battle->unk6FF8--;
}
