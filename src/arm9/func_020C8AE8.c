#include "types.h"

typedef struct ObjSize020C8AE8 {
    u8 widthShift;
    u8 heightShift;
} ObjSize020C8AE8;

typedef union ObjSizeArg020C8AE8 {
    ObjSize020C8AE8 size;
    u32 all;
} ObjSizeArg020C8AE8;

extern const ObjSize020C8AE8 g_arm9_0211BD54[][4];

void sub_020C9114(void);
void sub_020C90B4(void);
void sub_020C8CB8(void);
void sub_020C8C80(void *canvas, u32 charBase, s32 areaWidth, s32 areaHeight, s32 bpp, void (*clear)(void),
                  void (*drawGlyph)(void), void (*clearArea)(void), ObjSizeArg020C8AE8 param);

/* NitroSDK MATH_CountLeadingZeros (asm in the SDK itself) */
static inline u32 CountLeadingZeros(u32 x)
{
    asm { clz x, x }
    return x;
}

static inline const ObjSize020C8AE8 *GetMaxObjSize(s32 width, s32 height)
{
    const s32 w = width >= 8 ? 3 : 31 - CountLeadingZeros(width);
    const s32 h = height >= 8 ? 3 : 31 - CountLeadingZeros(height);

    return &g_arm9_0211BD54[h][w];
}

void func_arm9_020C8AE8(void *canvas, u32 charBase, s32 areaWidth, s32 areaHeight, s32 bpp)
{
    const ObjSize020C8AE8 *size = GetMaxObjSize(areaWidth, areaHeight);
    ObjSizeArg020C8AE8 param;

    param.size.widthShift = size->widthShift;
    param.size.heightShift = size->heightShift;
    sub_020C8C80(canvas, charBase, areaWidth, areaHeight, bpp, sub_020C9114, sub_020C90B4, sub_020C8CB8, param);
}