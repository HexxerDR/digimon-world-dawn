#include "types.h"

extern u8 *sub_0208245c(void);
extern void func_arm9_020823D8(u8 *);
extern u8 g_arm9_0214AFF8[];

void func_arm9_02046280(void)
{
    u8 *p = sub_0208245c();
    *(s16 *)(p + 0x6e) = *(s16 *)(p + 0x6e) + *(s16 *)(p + 0x6c);
    (*(void (**)(s32, s32))(p + 0x70))(*(s16 *)(p + 0x6a), *(s16 *)(p + 0x6e));
    if (*(s16 *)(p + 0x6e) >= 0 && *(s16 *)(p + 0x6e) <= 0x64) {
        return;
    }
    *(u16 *)(g_arm9_0214AFF8 + 8) = *(u16 *)(g_arm9_0214AFF8 + 8) & ~*(u16 *)(p + 0x68);
    func_arm9_020823D8(p);
}
