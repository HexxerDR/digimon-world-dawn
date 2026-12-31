#include "types.h"

extern s32 func_arm9_0202EAFC(s16);
extern void func_arm9_0202EA00(s32);
extern void func_02286C44(void);
extern void func_arm9_0203E960(u8, s16);
extern void func_arm9_0203EC50(void *);

void func_arm9_02044F04(u8 *p)
{
    if (func_arm9_0202EAFC(0xbbd) != 0) {
        func_arm9_0202EA00(0xbbb);
        *(s32 *)(p + 0x18) -= 2;
    } else {
        func_02286C44();
        func_arm9_0203E960(*(u16 *)(p + 2), 0x10);
    }
    func_arm9_0203EC50(p);
}
