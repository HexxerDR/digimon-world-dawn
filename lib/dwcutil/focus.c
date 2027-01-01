/* focus.c (ov03, 0x0222FD60): button sprites on the main screen of the Wi-Fi setup (focus.c of Nintendo's DWC utility). Our own C.
 * A pair of them from one of four pairs of cells, or the four of cells 6 to 9; showing one set takes the last one away.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "ov03_util.h"

typedef struct {
    Ov03Cell *sprites[4];
} Ov03Focus;

/* 0x0224F81C */
const u8 focus_CELL_IDX[4][2] = { { 10, 11 }, { 4, 5 }, { 2, 3 }, { 12, 13 } }; /* the cells of each pair */
/* 0x02253A30 */
Ov03Focus *MemFocus;

/* 0x0222FF68 DWCi_FOCUSlInit */
void DWCi_FOCUSlInit(void)
{
    MemFocus = DWCi_HEAPlAllocEx(sizeof(Ov03Focus), 4);
}

/* 0x0222FF48 DWCi_FOCUSlEnd */
void DWCi_FOCUSlEnd(void)
{
    DWCi_FOCUSlDelete();
    DWCi_HEAPlFree_(&MemFocus);
}

/* 0x0222FE8C DWCi_FOCUSlDisp */
void DWCi_FOCUSlDisp(s32 pair, s32 x0, s32 x1, s32 y)
{
    s32 i;

    DWCi_FOCUSlDelete();
    for (i = 0; i < 2; i++) {
        MemFocus->sprites[i] = DWCi_CEINlSetExCell(0, focus_CELL_IDX[pair][i], 1);
        DWCi_CELLlSetPriority(MemFocus->sprites[i], -1, 1);
    }
    DWCi_CELLlSetPosition(MemFocus->sprites[0], -1, x0, y);
    DWCi_CELLlSetPosition(MemFocus->sprites[1], -1, x1, y);
}

/* 0x0222FDA0 DWCi_FOCUSlDisp4 */
void DWCi_FOCUSlDisp4(s32 x0, s32 x1, s32 y0, s32 y1)
{
    s32 cell = 6;
    s32 i;

    DWCi_FOCUSlDelete();
    for (i = 0; i < 4; i++) {
        MemFocus->sprites[i] = DWCi_CEINlSetExCell(0, cell, 1);
        DWCi_CELLlSetPriority(MemFocus->sprites[i], -1, 1);
        cell++;
    }
    DWCi_CELLlSetPosition(MemFocus->sprites[0], -1, x0, y0);
    DWCi_CELLlSetPosition(MemFocus->sprites[1], -1, x1, y0);
    DWCi_CELLlSetPosition(MemFocus->sprites[2], -1, x0, y1);
    DWCi_CELLlSetPosition(MemFocus->sprites[3], -1, x1, y1);
}

/* 0x0222FD60 DWCi_FOCUSlDelete */
void DWCi_FOCUSlDelete(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (MemFocus->sprites[i] != 0) {
            DWCi_CELLlDelete(MemFocus->sprites[i]);
            MemFocus->sprites[i] = 0;
        }
    }
}
