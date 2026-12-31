#include "types.h"

/* GetCharIndex1D (NitroSystem g2d_CharCanvas.c) */

typedef struct ObjectSize {
    u8 widthShift;
    u8 heightShift;
} ObjectSize;

extern const ObjectSize g_arm9_0211BD54[4][4];

/* NitroSDK MATH_CountLeadingZeros (asm in the SDK itself) */
static inline u32 CountLeadingZeros(u32 x)
{
    u32 zeros;

    asm { clz zeros, x }
    return zeros;
}

static inline int ILog2(u32 x)
{
    return (int)(31 - CountLeadingZeros(x));
}

static inline const ObjectSize *GetMaxObjectSize(int w, int h)
{
    int log_w = (w >= 8) ? 3 : ILog2((u32)w);
    int log_h = (h >= 8) ? 3 : ILog2((u32)h);

    return &g_arm9_0211BD54[log_h][log_w];
}

u32 func_arm9_020C98D0(u32 cx, u32 cy, u32 areaWidth, u32 areaHeight, u32 objWidth, u32 objHeight)
{
    const u32 fullbits = (u32)(~0);
    u32 idx = 0;

    for (;;) {
        const u32 objWidthMaskInv = fullbits << objWidth;
        const u32 objHeightMaskInv = fullbits << objHeight;
        const u32 areaAWidth = areaWidth & objWidthMaskInv;
        const u32 areaAHeight = areaHeight & objHeightMaskInv;

        if (areaAHeight <= cy) {
            idx += areaWidth * areaAHeight;

            if (areaAWidth <= cx) {
                idx += (areaHeight - areaAHeight) * areaAWidth;

                cx -= areaAWidth;
                cy -= areaAHeight;
                areaWidth -= areaAWidth;
                areaHeight -= areaAHeight;
            } else {
                cy -= areaAHeight;
                areaWidth = areaAWidth;
                areaHeight -= areaAHeight;
            }
        } else {
            const u32 objHeightMask = ~objHeightMaskInv;

            if (areaAWidth <= cx) {
                idx += (u32)(areaAWidth * areaAHeight);

                cx -= areaAWidth;
                areaWidth -= areaAWidth;
                areaHeight = areaAHeight;
            } else {
                const u32 objWidthMask = ~objWidthMaskInv;
                idx += (u32)(cy & objHeightMaskInv) * areaAWidth;
                idx += (u32)(cx & objWidthMaskInv) << objHeight;
                idx += (u32)(cy & objHeightMask) << objWidth;
                idx += (u32)(cx & objWidthMask);
                return idx;
            }
        }

        {
            const ObjectSize *pobj = GetMaxObjectSize((int)areaWidth, (int)areaHeight);

            objWidth = pobj->widthShift;
            objHeight = pobj->heightShift;
        }
    }
}
