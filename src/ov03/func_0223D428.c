#include "types.h"

// DWCUtilAddressSettings_ShowMark (dwcutilui scenesetlist.c, pokebw2 template). Name in pokediamond's asm: ov13_0222C8E4.
// Shows the mark for one cell: sets the OAM position from a table, or hides it at x = 0x100.

typedef struct {
    u32 attr01;
    u16 attr2;
    u16 attr3;
} Ov03Oam;

typedef struct {
    u8 pad[0x18];
    Ov03Oam *marks[7];
} Ov03Work;

extern Ov03Work *data_02253AF4;
extern u16 data_0224FE1C[];
extern u16 data_0224FE24[];
extern u16 data_0224FE2C[];
extern u8 data_0224FE68[][3];

s32 sub_0223cd14(s32);
void sub_0224a9d0(s32, s32, Ov03Oam *);

static inline void DWCUtilOam_SetPosition(Ov03Oam *oam, int x, int y)
{
    oam->attr01 = (oam->attr01 & ~(0x01ff0000 | 0xff)) | (u8)y | ((x & 0x1ff) << 16);
}

static inline void G2_SetOBJPriority(Ov03Oam *oam, int priority)
{
    oam->attr2 = (u16)((oam->attr2 & ~0xc00) | (priority << 10));
}

void func_ov03_0223D428(int mark, int frame, int row) {
    u16 x[5];
    Ov03Oam **oam;

    x[0] = data_0224FE1C[0];
    x[1] = data_0224FE2C[0];
    x[2] = data_0224FE2C[0];
    x[3] = data_0224FE24[0];
    x[4] = data_0224FE24[0];
    oam = &data_02253AF4->marks[row];
    if (mark == 1 || mark == 2) {
        if (sub_0223cd14(row) == 2) {
            oam = &data_02253AF4->marks[5];
        } else {
            oam = &data_02253AF4->marks[6];
        }
    }
    if (data_0224FE68[mark][frame] != 0) {
        sub_0224a9d0(0, data_0224FE68[mark][frame], *oam);
        DWCUtilOam_SetPosition(*oam, x[mark], 0);
        G2_SetOBJPriority(*oam, 3);
        return;
    }
    DWCUtilOam_SetPosition(*oam, 0x100, 0);
}
