#include "types.h"
#include "ov07_u.h"

void func_02030714(s32);
s32 func_020307FC(void);
u32 *func_0228C0B0(u8 *);

u8 func_ov07_0228B398(u8 *p)
{
    s32 n;
    u32 *f;
    func_02030714(*(s32 *)(p + 0x38));
    n = func_020307FC();
    f = func_0228C0B0(p);
    if (n >= 3) {
        return *f == 0;
    }
    return (*f & (1 << (n + 1))) == 0;
}
