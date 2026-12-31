#include "types.h"

/* NitroSystem's NNSG2dPaletteData layout (fmt, bExtendedPlt, szByte, pRawData). */
typedef struct {
    u32 fmt;
    s32 bExtendedPlt;
    u32 szByte;
    void *pRawData;
} PalData_0207D91C;

void sub_0204cba0(s32, u32, s32);
void sub_0204cbb4(s32, u32, s32);

void func_arm9_0207D91C(s32 bg, PalData_0207D91C *pal)
{
    if (bg <= 3) {
        sub_0204cba0(0x100, (u32)(pal->szByte << 0xF) >> 0x10, (s32)pal->pRawData);
        return;
    }
    sub_0204cbb4(0x100, (u32)(pal->szByte << 0xF) >> 0x10, (s32)pal->pRawData);
}
