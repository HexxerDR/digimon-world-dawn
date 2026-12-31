#include "types.h"
#include "ov02_b.h"

/* 0x02241828: run the BG scroll animations (4 main + 4 sub BGs) and apply the positions. */
void func_ov02_02241828(void) {
    s32 i;
    BgScrollAnim *anim;
    anim = g_Battle->bgAnimMain;
    for (i = 0; i < 4; i++, anim++) {
        if (anim->count > 0) {
            if (anim->delay > 0) {
                anim->delay--;
            } else {
                g_Battle->bgPosMain[i].x.w += anim->dx;
                g_Battle->bgPosMain[i].y.w += anim->dy;
                anim->count--;
            }
            func_0204B62C(i, g_Battle->bgPosMain[i].x.h.hi, g_Battle->bgPosMain[i].y.h.hi);
        }
    }
    anim = g_Battle->bgAnimSub;
    for (i = 0; i < 4; i++, anim++) {
        if (anim->count > 0) {
            if (anim->delay > 0) {
                anim->delay--;
            } else {
                g_Battle->bgPosSub[i].x.w += anim->dx;
                g_Battle->bgPosSub[i].y.w += anim->dy;
                anim->count--;
            }
            func_0204B64C(i, g_Battle->bgPosSub[i].x.h.hi, g_Battle->bgPosSub[i].y.h.hi);
        }
    }
}
