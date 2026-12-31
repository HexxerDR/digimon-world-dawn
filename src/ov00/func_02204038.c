#include "types.h"
#include "ov00_t.h"

extern u8 D_02217344[];
extern u16 D_02217354[];
extern u8 D_022174D4[];
extern s32 D_0218EA0C;
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, s32);
extern void sub_021fef0c(u16);
extern void sub_0201a154(void *, s32, s32);

static inline void Pre(s32 p)
{
    if (p != 0) {
        sub_020807cc();
    }
}

void func_ov00_02204038(void)
{
    s32 p = *(s32 *)(D_02217344 + 0xc);
    u16 *arr;
    s32 i;
    if (p != 0) {
        Pre(p);
        sub_020c6d28(D_0218EA0C, p);
        *(s32 *)(D_02217344 + 0xc) = 0;
    }
    arr = D_02217354;
    i = 0;
    do {
        if (arr[i] != 0xFFFF) {
            sub_021fef0c(arr[i]);
            sub_021fef0c(arr[i] + 1);
            arr[i] = 0xFFFF;
        }
        i = i + 1;
    } while (i < 0x10);
    sub_0201a154(D_022174D4, 0xff, 0x140);
    D_02217344[0] = 0;
}
