#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. Stores one byte, then tail-jumps to 0x0208E0E4. */
void func_0208E0E4(void);

void func_ov03_02227F6C(void *unused, u8 *dst, u8 val) {
    *dst = val;
    func_0208E0E4();
}
