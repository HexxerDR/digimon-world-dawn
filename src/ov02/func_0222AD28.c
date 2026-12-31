#include "types.h"
#include "ov02_a.h"

void func_ov02_02228D84(void);

/* 0x0222AD28 */
void func_ov02_0222AD28(s32 value) {
    g_Battle->unk4828 = value;
    func_02049B28(func_ov02_02228D84);
}
