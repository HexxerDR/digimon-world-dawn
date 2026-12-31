#include "types.h"
#include "nitro_hwreg.h"

typedef struct {
    u16 lo : 14;
    u16 sz : 2;
} B0204A5D0;

u32 func_arm9_0204A5D0(s32 n) {
    B0204A5D0 a, b, c, d;
    if (n == 0) {
        a = *(B0204A5D0 *)REG_DB_BG0CNT_ADDR;
        return a.sz;
    }
    if (n == 1) {
        b = *(B0204A5D0 *)REG_DB_BG1CNT_ADDR;
        return b.sz;
    }
    if (n == 2) {
        c = *(B0204A5D0 *)REG_DB_BG2CNT_ADDR;
        return c.sz;
    }
    if (n == 3) {
        d = *(B0204A5D0 *)REG_DB_BG3CNT_ADDR;
        return d.sz;
    }
}

