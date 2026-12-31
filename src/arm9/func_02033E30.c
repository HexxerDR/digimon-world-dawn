#include "types.h"
#include "arm9_ca.h"

extern void *sub_0208245c(void);
extern void func_arm9_0202EA98(s32);

void func_arm9_02033E30(void)
{
    s16 *p = (s16 *)sub_0208245c();

    switch (p[0xe]) {
    case 0:
        p[0xe] = 0x258;
        break;
    case 0x1f4:
        g_arm9_02134BE0[0x38d]++;
        if (g_arm9_02134BE0[0x38d] > 0xdbb9fc0) {
            g_arm9_02134BE0[0x38d] = 0xdbb9fc0;
        }
        break;
    case 0x258:
        break;
    }
    if (func_arm9_0202EAFC(0xc4f) != 0) {
        return;
    }
    if (func_arm9_0202EAFC(0xbb9) != 0) {
        return;
    }
    func_arm9_0202EA98(0xc27);
}
