#include "types.h"
#include "ov02_b.h"

void func_ov02_0224EF10(u8 n) {

    u8 *d20;
    WindowParams w;
    u16 y;
    u32 v;
    func_0204A8E0(1, 0, 5, 0x20, 0xE, 0);
    d20 = (u8 *)&data_ov02_0225ED20;
    data_ov02_0225EF18.unk20 = func_0204A32C(1, -1, data_ov02_0225ED18.unk18);
    v = func_0207E2E4(data_ov02_0225ED18.unk8, data_ov02_0225ED18.unk14);
    func_0204CBA0(0x40, v / 2, data_ov02_0225ED18.unk14->unkC);

    w.unk0 = 1;
    w.unk2 = data_ov02_0225EF18.unk20;
    w.unk4 = 4;
    if (n < 5) {
        y = 5;
    } else {
        n -= 3;
        y = 11;
    }
    n = n * 6 + 1;
    w.x = n;
    w.y = y;
    w.unkA = 0;
    w.unkC = 0;
    w.w = 6;
    w.h = 8;
    w.data = *(u16 **)(d20 + 0x14) + 6;
    w.unk18 = (*(u16 **)(d20 + 0x14))[0] / 8;
    w.unk1A = (*(u16 **)(d20 + 0x14))[1] / 8;
    func_0204A3A4(&w);
    func_0204B62C(1, 0, 0);
}
