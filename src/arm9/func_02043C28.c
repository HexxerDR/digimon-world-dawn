#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad0[0xc];
    u16 flags;
} G0214AFF8;

extern G0214AFF8 g_arm9_0214AFF8;

void func_arm9_02043C28(s32 a)
{
    s32 r = func_arm9_02049800(a);
    if ((g_arm9_0214AFF8.flags & 2) != 0) {
        return;
    }
    g_arm9_0214AFF8.flags |= 2;
    sub_02042ca8(a, r);
    func_arm9_0202EA00(0xc29);
}
