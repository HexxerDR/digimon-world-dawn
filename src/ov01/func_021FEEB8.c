#include "types.h"
#include "ov01_w.h"

extern u32 DAT_0218EA0C[];
extern u32 DAT_0218EA10[];

u32 *sub_021fee20(u32 a);
s32 sub_020c6d68(u32 a, u32 b, s32 c);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);
void sub_020807cc(void);
void sub_020c6d28(u32, u32 *);
void sub_02007788(u32 *p, s32 d);
void sub_02007860(u32 *p, s32 d);
void sub_02007938(u32 *p, s32 d);

u32 func_ov01_021FEEB8(s32 *param_1, u32 param_2, u32 param_3)
{
    u32 *puVar1;
    s32 iVar2;
    s32 iVar3;
    u32 uVar4;
    u32 uVar5;

    puVar1 = sub_021fee20(param_3);
    if (puVar1 == (u32 *)0) {
        return 0;
    }
    uVar5 = ((*puVar1 >> 8) + 0xf) & 0xfffffff0;
    iVar2 = sub_020c6d68(DAT_0218EA0C[0], uVar5, 0x10);
    if (iVar2 != 0) {
        sub_020807b4();
    }
    iVar3 = sub_0202a5f4();
    if (iVar3 != 0) {
        uVar4 = sub_020807f4();
        if (uVar4 <= DAT_0218EA10[0]) {
            uVar4 = DAT_0218EA10[0];
        }
        DAT_0218EA10[0] = uVar4;
    }
    *param_1 = iVar2;
    if (*param_1 == 0) {
        if (puVar1 != (u32 *)0) {
            sub_020807cc();
        }
        sub_020c6d28(DAT_0218EA0C[0], puVar1);
        return 0;
    }
    switch (*puVar1 & 0xf0) {
    case 0x10:
        sub_02007788(puVar1, *param_1);
        break;
    case 0x20:
        sub_02007860(puVar1, *param_1);
        break;
    case 0x30:
        sub_02007938(puVar1, *param_1);
        break;
    }
    if (puVar1 != (u32 *)0) {
        sub_020807cc();
    }
    sub_020c6d28(DAT_0218EA0C[0], puVar1);
    return uVar5;
}
