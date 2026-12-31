#include "types.h"

void func_02084E4C(s32 a);
s32 func_02084EE8(void);
void *func_02084DD4(u16 a);
void func_0200748C(void *src, void *dst, s32 size);

s32 func_ov03_0222EBEC(u8 *dst, s32 count)
{
    s32 i;
    s32 n;

    func_02084E4C(1);
    n = func_02084EE8();
    if (n > 0) {
        for (i = 0; i < n; i++, dst += 0xc0) {
            if (i >= count) {
                break;
            }
            func_0200748C(func_02084DD4((u16)i), dst, 0xc0);
        }
    }
    func_02084E4C(0);
    return n;
}
