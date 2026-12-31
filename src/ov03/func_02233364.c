#include "types.h"

/* DWC utility UI task (pokebw2 dwcutilui keyboard.c taskEnd* shape, inverted): slides the menu up by 12 per
   frame until it reaches its rest row, then shows the second part and switches the task to 0x022332C8. */
typedef struct OamAttr_02233364 {
    u32 attr01;
    u16 attr2;
    u16 attr3;
} OamAttr_02233364;

typedef struct Pos_02233364 {
    u16 x;
    u16 y;
} Pos_02233364;

typedef struct Work_02233364 {
    u8 pad0[0x10];
    OamAttr_02233364 *oams[1]; /* 0x10 */
} Work_02233364;

extern Work_02233364 *data_02253A40;
extern Pos_02233364 data_0224FB7C[];
extern u8 data_022332C8[];

void func_ov03_022326B0(s32 a, s32 b);
void sub_0224cc74(void *task, void *func);

static inline void G2_GetOBJPosition(const OamAttr_02233364 *oam, u32 *x, u32 *y)
{
    *x = (u32)((oam->attr01 & 0x01ff0000) >> 16);
    *y = (u32)((oam->attr01 & 0xff) >> 0);
}

void func_ov03_02233364(void *task, void *arg)
{
    OamAttr_02233364 *oam;
    int x;
    int y;

    oam = data_02253A40->oams[0];
    G2_GetOBJPosition(oam, (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > data_0224FB7C[0].y) {
        func_ov03_022326B0(0, y);
        return;
    }
    func_ov03_022326B0(0, data_0224FB7C[0].y);
    func_ov03_022326B0(1, 0xc0);
    sub_0224cc74(task, data_022332C8);
}
