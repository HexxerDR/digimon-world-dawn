#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_0214AFF8[];
extern u32 sub_0208245c(void);
extern void sub_0203ebc4(s32);
extern void func_arm9_020823D8(u8 *);

void func_arm9_02042D98(void)
{
    u8 *p;
    p = (u8 *)sub_0208245c();
    if ((*(u16 *)((u8 *)g_arm9_0214AFF8 + 0xc) & 8) != 0) {
        return;
    }
    sub_0203ebc4(((s16 *)p)[0x12] & 0xff);
    func_arm9_020823D8(p);
}
