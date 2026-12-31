#include "types.h"

/* SetAnimCtrlCurrentFrameImpl_ (newer NitroSystem, Dawn build has no active-frame update). */
u32 func_arm9_020C7EA4(u8 *animCtrl, u16 frameIdx)
{
    u8 *seq = *(u8 **)(animCtrl + 0x18);
    u8 *base;

    if (frameIdx < *(u16 *)seq) {
        base = *(u8 **)(seq + 0xc);
        *(u8 **)animCtrl = base + (frameIdx << 3);
        return 1;
    }
    return 0;
}
