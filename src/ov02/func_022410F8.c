#include "types.h"
#include "ov02_b.h"

typedef struct Obj022410F8 {
    u8 unk0[0x16];
    u16 x : 16;   /* 0x16 (bitfield: see BattleFx.y) */
} Obj022410F8;

/* Moves the effect objects of each active slot at battle+0x6CA8 up while the timer runs, then frees them. */
void func_ov02_022410F8(void) {
    s32 i;
    s32 j;
    u16 obj;
    BattleFx *fx = g_Battle->fx;
    for (i = 0; i < 12; i++, fx++) {
        if (fx->id != -1) {
            obj = fx->obj;
            j = 0;
            if (fx->timer != 0) {
                fx->timer--;
                fx->y.w -= fx->dir == 0 ? 0x8000 : 0x4000;
                for (; j < 5; obj++, j++) {
                    Obj022410F8 *o = func_02058E64(obj);
                    if (o == NULL) {
                        break;
                    }
                    func_02058F3C(obj, o->x, fx->y.h.hi);
                }
            } else {
                for (; j < 5; obj++, j++) {
                    if (func_02058E64(obj) == NULL) {
                        break;
                    }
                    func_02058DCC(obj);
                }
                fx->id = -1;
            }
        }
    }
}
