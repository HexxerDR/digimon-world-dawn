#include "types.h"

/* InitCharCanvas (newer NitroSystem): fills the canvas fields; Dawn's version takes four stack words after the register args. */
void func_arm9_020C8C80(u8 *pCC, u32 charBase, u32 areaWidth, u32 areaHeight, u32 dstBpp,
                        u32 a6, u32 a7, u32 a8, u32 a9)
{
    *(u32 *)(pCC + 0x4) = areaWidth;
    *(u32 *)(pCC + 0x8) = areaHeight;
    pCC[0xc] = dstBpp;
    *(u32 *)(pCC + 0x0) = charBase;
    *(u32 *)(pCC + 0x14) = a6;
    *(u32 *)(pCC + 0x18) = a7;
    *(u32 *)(pCC + 0x1c) = a8;
    *(u32 *)(pCC + 0x10) = a9;
}
