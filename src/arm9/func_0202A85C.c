#include "types.h"

extern u8 *sub_0208245c(void);
extern u32 sub_02080abc(void);
extern s32 sub_0208114c(void);
extern void sub_0202ac48(u8 *);
extern void func_arm9_0202A8F0(u8 *);

typedef void (*Cb0202A85C)(s16, s16, u8 *);

void func_arm9_0202A85C(void)
{
    u8 *o;
    Cb0202A85C f;

    o = sub_0208245c();
    if (*(s16 *)(o + 0x1e) > 0) {
        *(s16 *)(o + 0x1e) = *(s16 *)(o + 0x1e) - 1;
        return;
    }
    if ((*(u16 *)(o + 0x22) & 0x80) != 0) {
        return;
    }
    switch (*(s16 *)(o + 0x1c)) {
    case 0:
        if (sub_02080abc() != 0) {
            return;
        }
        if (sub_0208114c() != 0) {
            return;
        }
        *(s16 *)(o + 0x1c) = 0x1f4;
    case 0x1f4:
        sub_0202ac48(o);
        f = *(Cb0202A85C *)(o + 0x4c);
        if (f != 0) {
            f(*(s16 *)(o + 0x26), *(s16 *)(o + 0x28), o);
        }
        func_arm9_0202A8F0(o);
        break;
    }
}
