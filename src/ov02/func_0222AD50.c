#include "types.h"
#include "ov02_a.h"

void func_ov02_02228DB4(void);

/* 0x0222AD50 */
void func_ov02_0222AD50(u8 a, u8 b) {
    g_Battle->unk482F = a;
    g_Battle->unk482E = b;
    func_02049B28(func_ov02_02228DB4);
}
