#include "types.h"
#include "arm9_d.h"

typedef void (*Cb)(void *, s32);
typedef void (*Cb1)(void *);

extern s32 sub_02006fdc(void);
extern void sub_020da294(s32);
extern void sub_020075bc(s32, void *, s32);
extern void sub_02005CE4(u16 *p, u32 n);
extern void sub_02005d08(void);
extern s32 sub_020dadc8(void);
extern s32 sub_020dae80(void);
extern u8 g_021F81E0[] __attribute__((aligned(4)));
extern u8 g_arm9_021F82C0[];
extern u8 g_arm9_0212F794[];
extern u8 g_arm9_0212F7AC[];
extern u8 g_arm9_0212F7C4[];

s32 func_arm9_020DBA2C(s32 a, s32 b)
{
    (*(s32 *)(g_021F81E0 + 0x10) == 1) || (sub_02006fdc(), 0);
    *(s32 *)(g_021F81E0 + 0x30) = 0x240;
    *(s32 *)(g_021F81E0 + 0x28) = 0x80;
    if (*(Cb *)(g_021F81E0 + 0x18) != 0) {
        (*(Cb *)(g_021F81E0 + 0x18))(g_arm9_0212F794, *(s32 *)(g_021F81E0 + 0x30));
    }
    if (*(Cb *)(g_021F81E0 + 0x18) != 0) {
        (*(Cb *)(g_021F81E0 + 0x18))(g_arm9_0212F7AC, *(s32 *)(g_021F81E0 + 0x28));
    }
    *(s32 *)(g_021F81E0 + 0x38) = a;
    sub_020da294(3);
    if (a == 1 || a == 3 || a == 5) {
        sub_020075bc(b, g_arm9_021F82C0, 0xc0);
        sub_02005CE4((u16 *)g_arm9_021F82C0, 0xc0);
        sub_02005d08();
        if (*(s32 *)(g_021F81E0 + 0x24) != 0) {
            return sub_020dadc8();
        }
        return sub_020dae80();
    }
    if (*(Cb *)(g_021F81E0 + 0x18) != 0) {
        (*(Cb *)(g_021F81E0 + 0x18))(g_arm9_0212F7C4, a);
    }
    return 0;
}
