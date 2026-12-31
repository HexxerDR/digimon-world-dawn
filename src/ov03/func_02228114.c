#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. Three calls to 0x02228010 over halves of the buffer, with h = n / 2. */
s32 __aeabi_idivmod(s32, s32);
void func_02228010(void *a, void *b, s32 n);

void func_ov03_02228114(u8 *p, s32 n, u8 *c) {
    s32 h = __aeabi_idivmod(n, 2);
    func_02228010(c, p + h, h);
    func_02228010(c + h, p, h);
    func_02228010(p, c, n);
}
