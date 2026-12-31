#include "types.h"

extern u8 *func_arm9_02082478(void);
extern void sub_0204fbdc(u8);
extern void sub_0204fc90(u8, s32, s32, s16, s16, s32);
extern void sub_0204fd1c(u8, s32, s32, s16, s16, s32);
extern void sub_0204ff40(u8);
extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);
extern void sub_0202b404(s32);
extern void sub_02051BC4(u8 *);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, void *);
extern void func_arm9_020823D8(u8 *);
extern s32 g_arm9_0218EA0C[];

void func_arm9_0203D234(void)
{
    u8 *p = func_arm9_02082478();
    void *q;

    if (p == 0) return;
    sub_0204fbdc(p[0x36]);
    if (*(u16 *)(p + 0x2c) & 2) {
        sub_0204fc90(p[0x36], *(s16 *)(p + 0x32), *(s16 *)(p + 0x34), *(s16 *)(p + 0x4a), *(s16 *)(p + 0x4c), *(s32 *)(p + 0x6c));
    } else {
        sub_0204fd1c(p[0x36], *(s16 *)(p + 0x32), *(s16 *)(p + 0x34), *(s16 *)(p + 0x4a), *(s16 *)(p + 0x4c), *(s32 *)(p + 0x6c));
    }
    sub_0204ff40(p[0x36]);
    if (*(s32 *)(p + 0x60) != 0xffff) {
        if (*(u16 *)(p + 0x2c) & 1) sub_0207ad14(*(s32 *)(p + 0x60));
        else sub_0207ac54(*(s32 *)(p + 0x60));
    }
    if (*(s32 *)(p + 0x68) != 0) sub_0202b404(*(s32 *)(p + 0x68));
    sub_02051BC4(p + 0x38);
    q = *(void **)(p + 0x6c);
    if (q != 0) sub_020807cc();
    sub_020c6d28(g_arm9_0218EA0C[0], q);
    func_arm9_020823D8(p);
}
