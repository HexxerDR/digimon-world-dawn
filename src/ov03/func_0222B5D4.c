#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. 0x02006490 returns the 64-bit tick count. */
unsigned long long func_02006490(void);

unsigned long long func_ov03_0222B5D4(void) {
    return (func_02006490() << 6) / 0x82EA;
}
