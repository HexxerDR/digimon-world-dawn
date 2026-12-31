#include "types.h"
#include "ov02_a.h"

/* 0x02231DD0 (function index splits it at 0x02231DD4 because of the arg-spill push) */
void func_ov02_02231DD0(Word4 p, Word4 q, s32 sel, s16 y, s16 step) {
    s32 n;
    func_02058F78(1, 0x1E, p, q, 10, y + 12);
    n = 0;
    if (sel == 0) {
        n = 2;
    }
    func_02058F78(1, 0x1F, p, q, n + 6, y + step);
    n = 0;
    if (sel == 1) {
        n = 2;
    }
    func_02058F78(1, 0x20, p, q, n + 6, y + step * 2);
    n = 0;
    if (sel == 2) {
        n = 2;
    }
    func_02058F78(1, 0x21, p, q, n + 6, y + step * 3);
    n = 0;
    if (sel == 3) {
        n = 2;
    }
    func_02058F78(1, 0x22, p, q, n + 6, y + step * 4);
    n = 0;
    if (sel == 4) {
        n = 2;
    }
    func_02058F78(1, 0x23, p, q, n + 6, y + step * 5);
}
