#include "types.h"
#include "ov02_a.h"

/* 0x0223B220 */
void func_ov02_0223B220(void) {
    s32 i;
    BattleFx *fx = g_Battle->fx;
    for (i = 11; i >= 6; i--) {
        if (fx->active) {
            func_02058DCC(fx->id + 0x2C);
            func_0205335C(&fx->obj);
            fx->active = 0;
        }
        fx++;
    }
}
