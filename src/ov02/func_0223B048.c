#include "types.h"
#include "ov02_a.h"

void func_ov02_0223B278(BattleFx *fx);

/* 0x0223B048 */
void func_ov02_0223B048(void) {
    s32 i;
    BattleFx *fx = g_Battle->fx;
    for (i = 6; i <= 11; i++) {
        if (fx->active == 1) {
            func_ov02_0223B278(fx);
            func_02053444(&fx->obj, fx->obj.x, fx->obj.y);
            func_02058F3C(fx->id + 0x2C, fx->obj.x, fx->obj.y);
        } else if (fx->active == 2) {
            fx->active = 1;
        }
        fx++;
    }
}
