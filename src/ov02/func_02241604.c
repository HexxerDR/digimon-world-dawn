#include "types.h"
#include "ov02_b.h"

void func_ov02_02241604(void) {
    s32 i;
    s8 *p = g_Battle->unk6F48;
    for (i = 0; i < 6; i++, p++) {
        if (*p != -1 && func_021FED14(*p, 0) == 1) {
            func_021FD994(*p, 0, -1, 0);
            *p = -1;
        }
    }
}
