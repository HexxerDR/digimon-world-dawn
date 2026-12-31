#include "types.h"

/* DWC utility UI task (pokebw2 dwcutilui keyboard.c taskEnd* shape, inverted): slides the keyboard up by 12 per
   frame until it reaches its rest row, then shows the second part and switches the task to 0x02231BAC. */
typedef struct OamAttr_02231C5C {
    u32 attr01;
    u16 attr2;
    u16 attr3;
} OamAttr_02231C5C;

typedef struct Pos_02231C5C {
    u16 x;
    u16 y;
} Pos_02231C5C;

typedef struct Work_02231C5C {
    u8 pad0[0x30];
    OamAttr_02231C5C *oams[47]; /* 0x030 */
    u8 padEC[0x31];
    u8 mode;                    /* 0x11d */
} Work_02231C5C;

extern Work_02231C5C *data_02253A3C;
extern Pos_02231C5C data_0224F898[];
extern u8 data_02231BAC[];

void func_ov03_02230D20(s32 mode, s32 variant, s32 y);
void sub_0224cc74(void *task, void *func);

static inline void G2_GetOBJPosition(const OamAttr_02231C5C *oam, u32 *x, u32 *y)
{
    *x = (u32)((oam->attr01 & 0x01ff0000) >> 16);
    *y = (u32)((oam->attr01 & 0xff) >> 0);
}

void func_ov03_02231C5C(void *task, void *arg)
{
    OamAttr_02231C5C *oam;
    int x;
    int y;

    oam = data_02253A3C->oams[0];
    G2_GetOBJPosition(oam, (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > data_0224F898[0].y) {
        func_ov03_02230D20(data_02253A3C->mode, 0, y);
        return;
    }
    func_ov03_02230D20(data_02253A3C->mode, 0, data_0224F898[0].y);
    func_ov03_02230D20(data_02253A3C->mode, 1, 0xc0);
    sub_0224cc74(task, data_02231BAC);
}
