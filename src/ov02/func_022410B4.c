#include "types.h"
#include "ov02_b.h"

void func_ov02_022410B4(void) {
    if (g_Battle->unk6C96 == 0) {
        return;
    }
    g_Battle->unk6C96--;
    if (g_Battle->unk6C96 != 0) {
        return;
    }
    func_ov02_0222CD38();
}
