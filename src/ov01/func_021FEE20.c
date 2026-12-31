#include "types.h"
#include "ov01_w.h"

extern u8 DAT_0221A9DC[];
extern u32 DAT_0221A9B4[];
extern u32 DAT_0218EA0C[];
extern u32 DAT_0218EA10[];

void sub_0200a8f0(void *obj, u32 a, s32 b);
void sub_0200a95c(void *obj, void *src, s32 n);
s32 sub_020c6d68(u32 a, u32 b, s32 c);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);

s32 func_ov01_021FEE20(s32 param_1)
{
    s32 iVar1;
    s32 iVar2;
    u32 uVar3;
    s32 iVar4;

    sub_0200a8f0(DAT_0221A9DC, DAT_0221A9B4[param_1 * 2], 0);
    iVar4 = param_1 * 2 + 1;
    iVar1 = sub_020c6d68(DAT_0218EA0C[0], DAT_0221A9B4[iVar4], -8);
    if (iVar1 != 0) {
        sub_020807b4();
    }
    iVar2 = sub_0202a5f4();
    if (iVar2 != 0) {
        uVar3 = sub_020807f4();
        if (uVar3 <= DAT_0218EA10[0]) {
            uVar3 = DAT_0218EA10[0];
        }
        DAT_0218EA10[0] = uVar3;
    }
    sub_0200a95c(DAT_0221A9DC, (void *)iVar1, DAT_0221A9B4[iVar4]);
    return iVar1;
}
