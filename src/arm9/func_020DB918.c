#include "types.h"
#include "arm9_d.h"

typedef void (*Cb)(void *, s32);
typedef void (*Cb1)(void *);


extern s32 sub_02006fdc(void);
extern void sub_020da294(s32);
extern s32 sub_02010f74(void);
extern s32 sub_020da314(void);
extern u8 g_021F81E0[] __attribute__((aligned(4)));
extern u8 g_arm9_0212F748[];
extern u8 g_arm9_0212F760[];
extern u8 g_arm9_0212F778[];

s32 func_arm9_020DB918(s32 a, s16 b, s16 c)
{
    (*(s32 *)(g_021F81E0 + 0x10) == 1) || (sub_02006fdc(), 0);
    *(s32 *)(g_021F81E0 + 0x30) = 0x140;
    *(s32 *)(g_021F81E0 + 0x28) = 0x100;
    if (*(Cb1 *)(g_021F81E0 + 0x18) != 0) {
        (*(Cb *)(g_021F81E0 + 0x18))(g_arm9_0212F748, *(s32 *)(g_021F81E0 + 0x30));
    }
    if (*(Cb *)(g_021F81E0 + 0x18) != 0) {
        (*(Cb *)(g_021F81E0 + 0x18))(g_arm9_0212F760, *(s32 *)(g_021F81E0 + 0x28));
    }
    *(s32 *)(g_021F81E0 + 0x38) = a;
    sub_020da294(3);
    *(s16 *)(g_021F81E0 + 0xac) = b;
    *(s16 *)(g_021F81E0 + 0xd2) = c;
    *(s16 *)(g_021F81E0 + 0xb8) = sub_02010f74();
    *(s16 *)(g_021F81E0 + 0xd4) = 0xe4;
    *(s16 *)(g_021F81E0 + 0xd6) = 0x70;
    *(s16 *)(g_021F81E0 + 0xb0) = 1;
    *(s16 *)(g_021F81E0 + 0xb6) = 0;
    *(s16 *)(g_021F81E0 + 0xb2) = 0;
    *(s16 *)(g_021F81E0 + 0xae) = 1;
    *(s16 *)(g_021F81E0 + 0xb4) = (a == 2);
    if (a == 0 || a == 2 || a == 4) {
        return sub_020da314();
    }
    if (*(Cb *)(g_021F81E0 + 0x18) != 0) {
        (*(Cb *)(g_021F81E0 + 0x18))(g_arm9_0212F778, a);
    }
    return 0;
}
