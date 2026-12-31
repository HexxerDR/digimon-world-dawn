#include "types.h"

extern u32 g_arm9_021F34A0;

u32 func_02087750(void);
unsigned long long func_02006490(void);
void func_02088AAC(u8 *p, s32 a, s32 b);
s32 func_02006B84(void);
void func_02004E6C(s32 a);
void func_02006B98(s32 a);

s32 func_arm9_020874A4(u8 *obj)
{
    u32 retries;
    u32 r8;
    s32 r7;
    s32 zero;
    unsigned long long v;

    r8 = func_02087750();
    retries = 0;
    zero = retries;
    for (;;) {
        *(u32 *)(obj + 0x28) = r8;
        *(u8 *)(obj + 8) = 2;
        v = func_02006490();
        *(u32 *)(obj + 0x10) = (u32)(v >> 16);
        func_02088AAC(obj, 2, 0x18);
        r7 = func_02006B84();
        if (g_arm9_021F34A0 != 0) {
            *(u32 *)(obj + 4) = 1;
            func_02004E6C(zero);
        }
        func_02006B98(r7);
        if (*(u8 *)(obj + 8) == 4) {
            return 0;
        }
        if (g_arm9_021F34A0 != 0) {
            retries++;
            if (retries < 3) {
                continue;
            }
        }
        return 1;
    }
}
