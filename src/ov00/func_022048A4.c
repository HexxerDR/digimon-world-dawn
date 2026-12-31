#include "types.h"
#include "ov00_t.h"

extern u8 D_02217394[];
extern u8 D_02217396[];
extern u8 D_02217398[];
extern u8 D_0221739A[];
extern u8 D_0221739C[];

void func_ov00_022048A4(s32 i, s16 *a, s16 *b, s16 *c, s16 *d, u16 *e)
{
    if (a != 0) {
        *a = *(s16 *)(D_02217394 + i * 10);
    }
    if (b != 0) {
        *b = *(s16 *)(D_02217396 + i * 10);
    }
    if (c != 0) {
        *c = *(s16 *)(D_02217398 + i * 10);
    }
    if (d != 0) {
        *d = *(s16 *)(D_0221739A + i * 10);
    }
    if (e != 0) {
        *e = *(u16 *)(D_0221739C + i * 10);
    }
}
