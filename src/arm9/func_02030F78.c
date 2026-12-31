#include "types.h"
#include "arm9_d.h"

extern s32 sub_02030714(s32);
extern void func_arm9_0202BD2C(s32 a, u8 *b);
extern void sub_0201A154(u8 *, s32, s32);
extern u32 *sub_02032db8(s32);

void func_arm9_02030F78(u32 *a, s32 b)
{
    s32 n;
    s32 k;
    s32 i;
    u32 *p;

    k = sub_02030714(b);
    a[0] = 0;
    switch (k) {
    case 0:
        a[0] = a[0] | 0x1c;
        *((u8 *)a + 0x57) = 0;
        n = 1;
        break;
    case 1:
        a[0] = a[0] | 0x18;
        *((u8 *)a + 0x57) = 1;
        n = 2;
        break;
    case 2:
        a[0] = a[0] | 0x10;
        *((u8 *)a + 0x57) = 2;
        n = 3;
        break;
    case 3:
    case 5:
        *((u8 *)a + 0x57) = 3;
        n = 4;
        break;
    case 4:
        *((u8 *)a + 0x57) = 4;
        n = 5;
        break;
    }
    func_arm9_0202BD2C(b, (u8 *)(a + 6));
    sub_0201A154((u8 *)(a + 1), -1, 0x14);
    p = sub_02032db8(b);
    i = n - 1;
    (a + i)[1] = b;
    for (; i >= 1; i--) {
        if (*p == 0xffffffff) {
            return;
        }
        func_arm9_0202BD2C(*p, (u8 *)(a + 6));
        a[i] = *p;
        p = sub_02032db8(*p);
    }
}
