#ifndef NITRO_OAM_H
#define NITRO_OAM_H
#include "types.h"

/* NitroSDK g2_oam.h: a sprite's attributes and the reading of its position (pokebw2 gx.h, st g2.h) */
typedef struct {
    u32 attr01;
    u32 attr23;
} GXOamAttr;

#define GX_OAM_ATTR01_X_SHIFT 16
#define GX_OAM_ATTR01_X_MASK 0x01ff0000
#define GX_OAM_ATTR01_Y_SHIFT 0
#define GX_OAM_ATTR01_Y_MASK 0x000000ff

static inline void G2_GetOBJPosition(const GXOamAttr *oam, u32 *x, u32 *y)
{
    *x = (oam->attr01 & GX_OAM_ATTR01_X_MASK) >> GX_OAM_ATTR01_X_SHIFT;
    *y = (oam->attr01 & GX_OAM_ATTR01_Y_MASK) >> GX_OAM_ATTR01_Y_SHIFT;
}

/* DWC utility, dwc_util_oam_attr.h (pokebw2 lib/dwcutilui) */
static inline void DWCUtilOam_SetPosition(GXOamAttr *oam, int x, int y)
{
    oam->attr01 =
        (oam->attr01 & ~(GX_OAM_ATTR01_X_MASK | GX_OAM_ATTR01_Y_MASK)) | (u8)y | ((x & 0x1ff) << GX_OAM_ATTR01_X_SHIFT);
}

#endif
