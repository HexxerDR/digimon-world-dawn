#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x28];
    void *w28;
} O020E8C70;

extern s32 g_arm9_0218EA0C[];
extern s32 g_arm9_021FA8E0;

void func_arm9_020E8C70(void)
{
    O020E8C70 *o = (O020E8C70 *)sub_0208245c();
    void *q = o->w28;
    if (q != 0) {
        if (q != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], q);
        o->w28 = 0;
    }
    sub_0202de40();
    sub_0202de5c();
    func_arm9_0202EA98(0xc4b);
    g_arm9_021FA8E0 = 0;
}
