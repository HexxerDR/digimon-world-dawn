#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02227D1C[];
extern u8 DAT_02207540[];
extern u8 DAT_02207542[];
extern u8 DAT_02207544[];

void sub_021ffe40(s32 a);
s32 sub_0207d390(u32 a);
void sub_0207c37c(u32 a, s32 b, s32 c);

void func_ov01_021FFF2C(void)
{
    s32 cVar1;
    s32 ix;
    s32 iy;
    u8 *pcVar2;
    s16 *psVar3;
    s16 *psVar4;
    s32 iVar7;
    u8 *psVar8;

    iVar7 = 0;
    psVar8 = DAT_02227D1C;
    pcVar2 = DAT_02207540;
    psVar3 = (s16 *)DAT_02207542;
    psVar4 = (s16 *)DAT_02207544;
    do {
        if ((*(u32 *)(psVar8 + 4) & 1) != 0) {
            if ((*(u32 *)(psVar8 + 4) & 0x10000000) != 0) {
                sub_021ffe40(*(u32 *)(psVar8 + 8));
            } else if (sub_0207d390(*(u32 *)(psVar8 + 0xc)) != 0) {
                sub_021ffe40(*(u32 *)(psVar8 + 8));
            } else {
                cVar1 = DAT_02207540[0];
                ix = (cVar1 != 0) ? 0 : (*(s16 *)DAT_02207542 << 3);
                iy = (cVar1 != 0) ? 0 : (*(s16 *)DAT_02207544 << 3);
                sub_0207c37c(*(u32 *)(psVar8 + 0xc), *(s16 *)psVar8 + iy, *(s16 *)(psVar8 + 2) + ix);
            }
        }
        iVar7 = iVar7 + 1;
        psVar8 = psVar8 + 0x10;
    } while (iVar7 < 0x10);
}
