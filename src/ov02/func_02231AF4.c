#include "types.h"
#include "ov02_a.h"

/* 0x02231AF4 (function index splits it at 0x02231AF8 because of the arg-spill push) */
void func_ov02_02231AF4(Word4 p, Word4 q, s32 sel, s16 y) {
    s32 n;
    func_02058B9C(6, 0x100, 0x18, 0xD, 0, 0x1E);
    func_02058EB8(0x1E);
    func_02058F78(0, 0x1E, p, q, 10, y);
    n = 0;
    if (sel == 0) {
        n = 2;
    }
    func_02058B9C(8, data_02254540.pos[0][0], data_02254540.pos[0][1], 0xD, 0, 0x1F);
    func_02058EB8(0x1F);
    func_02058F78(0, 0x1F, p, q, n + 6, y + 2);
    n = 0;
    if (sel == 1) {
        n = 2;
    }
    func_02058B9C(0x14, data_02254540.pos[1][0], data_02254540.pos[1][1], 0xD, 0, 0x20);
    func_02058EB8(0x20);
    func_02058F78(0, 0x20, p, q, n + 6, y + 4);
    n = 0;
    if (sel == 2) {
        n = 2;
    }
    func_02058B9C(0xC, data_02254540.pos[2][0], data_02254540.pos[2][1], 0xD, 0, 0x21);
    func_02058EB8(0x21);
    func_02058F78(0, 0x21, p, q, n + 6, y + 6);
    n = 0;
    if (sel == 3) {
        n = 2;
    }
    func_02058B9C(0x18, data_02254540.pos[3][0], data_02254540.pos[3][1], 0xD, 0, 0x22);
    func_02058EB8(0x22);
    func_02058F78(0, 0x22, p, q, n + 6, y + 8);
    n = 0;
    if (sel == 4) {
        n = 2;
    }
    func_02058B9C(0xE, data_02254540.pos[4][0], data_02254540.pos[4][1], 0xD, 0, 0x23);
    func_02058EB8(0x23);
    func_02058F78(0, 0x23, p, q, n + 6, y + 10);
}
