#include "types.h"
#include "ov02_a.h"

typedef struct ResSet {
    s32 a;      /* 0x00 */
    s32 b;      /* 0x04 */
    s32 c;      /* 0x08 */
    u8 outA[4]; /* 0x0C */
    u8 outB[4]; /* 0x10 */
    u8 outC[4]; /* 0x14 */
} ResSet;

/* 0x02228CD0 */
void func_ov02_02228CD0(s32 id, ResSet *res) {
    s32 *src = func_0205ADF0(id);
    res->a = func_02081F10(res->outA, src[0]);
    res->b = func_02081E68(res->outB, src[1]);
    res->c = func_02081FB8(res->outC, src[2]);
}
