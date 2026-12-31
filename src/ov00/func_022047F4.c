#include "types.h"
#include "ov00_t.h"

extern u8 D_022174D4[];
extern u8 D_022174D6[];
extern u8 D_022174D8[];
extern u8 D_022174DA[];
extern u8 D_022174DC[];

void func_ov00_022047F4(s32 idx, s16 *a, s16 *b, s16 *c, s16 *d, u16 *e)
{
    if (a != 0) {
        *a = *(s16 *)(D_022174D4 + idx * 10);
    }
    if (b != 0) {
        *b = *(s16 *)(D_022174D6 + idx * 10);
    }
    if (c != 0) {
        *c = *(s16 *)(D_022174D8 + idx * 10);
    }
    if (d != 0) {
        *d = *(s16 *)(D_022174DA + idx * 10);
    }
    if (e != 0) {
        *e = *(u16 *)(D_022174DC + idx * 10);
    }
}
