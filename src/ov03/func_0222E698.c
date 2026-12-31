#include "types.h"

/* Wi-Fi setup utility (WCM-style wrapper): allocate the work buffer, start the
   connection manager with the event-queue callback, then poll events until done. */

void func_0222E7E8(void);
s32 func_0222E7A8(void);
void func_0222E76C(s32 v);
s32 func_0222E890(void *cb, u32 buf, u32 size);
void func_02004B48(s32 ms);
extern s32 data_02252520[];
extern s32 (*data_022524B4)(s32 a);
extern s32 data_02252504[];
extern u32 data_022524F0[];
extern u32 data_0225250C[];

/* InitAtermApcNetwork of the DWC utility library. The round-ups are done in 64 bits, as in the reference source
   (refs/pokebw2/lib/dwcutil/src/atermset.c, lines 1071 and 1073); the ROM adds 0x1f from a register for it
   (fn+0x3a, fn+0x4a), a 32-bit sum takes #0x1f */
typedef unsigned long long u64;

s32 func_ov03_0222E698(s32 n)
{
    s32 cont;
    s32 ret;
    s32 e;
    u32 buf;
    s32 a;
    u32 sz;

    cont = 1;
    data_02252520[0] = n;
    func_0222E7E8();
    a = n * 0xD0;
    data_02252504[0] = data_022524B4(a + 0x24D0 + n * 0xC0);
    if (data_02252504[0] == 0) {
        return -1;
    }
    buf = ((u64)data_02252504[0] + 0x1f) & ~0x1f;
    data_022524F0[0] = buf;
    sz = a + 0x2490;
    data_0225250C[0] = ((u64)buf + sz + 0x1f) & ~0x1f;
    if (func_0222E890((void *)func_0222E76C, buf, sz) == 0) {
        return -2;
    }
    do {
        func_02004B48(10);
        while ((e = func_0222E7A8()) != 0) {
            if (e == 4 || e == 5) {
            } else if (e == 6) {
                cont = 0;
                ret = 1;
            } else {
                cont = 0;
                ret = -2;
            }
        }
    } while (cont);
    return ret;
}

