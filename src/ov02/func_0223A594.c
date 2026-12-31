#include "types.h"
#include "ov02_a.h"

/* 0x0223A594 */
void func_ov02_0223A594(void) {
    s32 i;
    func_0204A984(3, 0xF, 2, 0x11, 0xC, 0);
    for (i = 0x9B; i <= 0xA7; i++) {
        func_02058F10(i);
    }
    for (i = 1; i <= 0x15; i++) {
        func_02051BC4(&g_Battle->objs4E94[i]);
    }
    func_0204B99C(3, g_Battle->bg[8].unk218);
}
