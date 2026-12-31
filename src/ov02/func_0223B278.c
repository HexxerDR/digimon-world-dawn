#include "types.h"
#include "ov02_a.h"

typedef struct Camera {
    s16 unk0;
    s16 x;       /* 0x02 */
    u8 unk4[6];
    s16 y;       /* 0x0A */
} Camera;

extern Camera data_0218A870;

/* 0x0223B278: place an effect sprite relative to its anchor and the camera */
void func_ov02_0223B278(BattleFx *fx) {
    s16 *pos = func_021FD930(fx->id, 0);
    if (fx->kind == 4 || fx->kind == 0x10 || fx->kind == 0x1C) {
        fx->obj.x = pos[1] - (fx->kind / 2) * 8 - data_0218A870.x;
    } else {
        fx->obj.x = pos[1] - data_0218A870.x;
    }
    fx->obj.y = pos[3] + 0x60 - data_0218A870.y;
}
