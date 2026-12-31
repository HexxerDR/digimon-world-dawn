#include "types.h"

/* NNS_G2dResetAnimCtrlState (newer NitroSystem): rewinds pCurrent, clears the time, tail-calls the tick. */
void sub_020c7ce4(u8 *, s32);

void func_arm9_020C7C0C(u8 *animCtrl)
{
    s32 fwd;

    fwd = *(s32 *)(animCtrl + 0x10) > 0;
    if ((fwd ^ *(s32 *)(animCtrl + 4)) != 0) {
        u8 *seq = *(u8 **)(animCtrl + 0x18);
        *(u8 **)animCtrl = *(u8 **)(seq + 0xc) + ((u32)*(u16 *)(seq + 2) << 3);
    } else {
        u8 *seq = *(u8 **)(animCtrl + 0x18);
        *(u8 **)animCtrl = *(u8 **)(seq + 0xc) + ((u32)*(u16 *)seq << 3) - 8;
    }
    *(s32 *)(animCtrl + 0xc) = 0;
    sub_020c7ce4(animCtrl, 0);
}
