#include "types.h"

/* setOffset (DWC utility scenesetlist.c; pokebw2 template) */
typedef struct OamAttr_0223D00C {
    u32 attr01;
    u16 attr2;
    u16 attr3;
} OamAttr_0223D00C;

typedef struct Work_0223D00C {
    u8 pad0[0x18];
    OamAttr_0223D00C *marks[7];   /* 0x18 */
    OamAttr_0223D00C *setupIcon;  /* 0x34 */
    u8 pad38[0xc];
    u8 moved;                     /* 0x44 */
} Work_0223D00C;

extern u16 data_02253AF0;
extern Work_0223D00C *data_02253AF4;

s32 sub_02000d98(s32, s32);
s32 sub_02000d40(s32, s32);

static inline void DWCUtilOam_SetPosition(OamAttr_0223D00C *oam, int x, int y)
{
    oam->attr01 = (oam->attr01 & ~(0x01ff0000 | 0xff)) | (u8)y | ((x & 0x1ff) << 16);
}

static inline void G2_GetOBJPosition(const OamAttr_0223D00C *oam, u32 *x, u32 *y)
{
    *x = (u32)((oam->attr01 & 0x01ff0000) >> 16);
    *y = (u32)((oam->attr01 & 0xff) >> 0);
}

void func_ov03_0223D00C(void)
{
    int top;
    int y;
    int markY;
    int x;
    int oamY;
    int i;

    top = sub_02000d98(data_02253AF0, 0x1d);
    y = 0x34 - sub_02000d40(data_02253AF0, 0x1d);
    if (data_02253AF4->setupIcon != NULL) {
        if (top == 0) {
            x = 0x26;
        } else {
            x = 0x100;
        }
        DWCUtilOam_SetPosition(data_02253AF4->setupIcon, x, y);
    }
    for (i = 0, markY = y; i < 5; i++, markY += 0x1d) {
        G2_GetOBJPosition(data_02253AF4->marks[i], (u32 *)&x, (u32 *)&oamY);
        DWCUtilOam_SetPosition(data_02253AF4->marks[i], x, markY);
    }
    if (top <= 2) {
        G2_GetOBJPosition(data_02253AF4->marks[5], (u32 *)&x, (u32 *)&oamY);
        DWCUtilOam_SetPosition(data_02253AF4->marks[5], x, y + (2 - top) * 0x1d);
    } else {
        DWCUtilOam_SetPosition(data_02253AF4->marks[5], 0x100, 0);
    }
    if (top >= 2 && top <= 6) {
        G2_GetOBJPosition(data_02253AF4->marks[6], (u32 *)&x, (u32 *)&oamY);
        DWCUtilOam_SetPosition(data_02253AF4->marks[6], x, y + (6 - top) * 0x1d);
    } else {
        DWCUtilOam_SetPosition(data_02253AF4->marks[6], 0x100, 0);
    }
    data_02253AF4->moved = TRUE;
}