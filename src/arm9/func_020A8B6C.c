#include "types.h"

/* DWC_SendUnreliableBitmap (NitroDWC dwc_transport.c). This ROM's build sends with
 * DWC_SendReliable where the public reference calls DWC_SendUnreliable. */
u8 DWC_GetMyAID(void);
BOOL DWC_SendReliable(u8 aid, const void *buffer, int size);

u32 func_arm9_020A8B6C(u32 bitmap, const void *buffer, int size)
{
    u8 aid;
    u32 bit;

    for (aid = 0; aid < 32; aid++) {
        bit = aid ? (1 << aid) : 1;
        if ((bitmap & bit) && (aid != DWC_GetMyAID())) {
            if (!DWC_SendReliable(aid, buffer, size)) {
                bitmap &= ~bit;
            }
        }
    }
    return bitmap;
}
