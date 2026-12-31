#include "types.h"

/* Thumb. Copies up to max entries (0xC0 bytes each, WMBssDesc-sized) of the locked AP list
   into buf and returns the list count (WCM_LockApList / WCM_CountApList / WCM_PointApList). */
extern void func_02084E4C(s32 lock);
extern s32 func_02084EE8(void);
extern void *func_02084DD4(u16 index);
extern void func_0200748C(const void *src, void *dst, u32 size);

s32 func_ov03_0222AE40(u8 *buf, s32 max)
{
    s32 n;
    s32 i;

    func_02084E4C(1);
    n = func_02084EE8();
    if (n > 0) {
        for (i = 0; i < n; i++, buf += 0xC0) {
            if (i >= max) {
                break;
            }
            func_0200748C(func_02084DD4(i), buf, 0xC0);
        }
    }
    func_02084E4C(0);
    return n;
}
