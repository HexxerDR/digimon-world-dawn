#include "types.h"
#include "ov02_a.h"

/* 0x0223A988 */
void func_ov02_0223A988(void) {
    BgRes *bg = &g_Battle->bg[1];
    func_0204A8E0(0, 0, 0, 0x20, 0x18, 0);
    func_0204B934(0, bg->unk218);
}
