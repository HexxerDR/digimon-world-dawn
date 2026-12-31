/* ov03_0222fd60: button sprites on the main screen of the Wi-Fi setup (focus.c of Nintendo's DWC utility). Our own C.
 * A pair of them from one of four pairs of cells, or the four of cells 6 to 9; showing one set takes the last one away.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "ov03_util.h"

typedef struct {
    Ov03Cell *sprites[4];
} Ov03Focus;

const u8 data_0224F81C[4][2] = { { 10, 11 }, { 4, 5 }, { 2, 3 }, { 12, 13 } }; /* the cells of each pair */
Ov03Focus *data_02253A30;

/* 0x0222FF68 DWCi_FOCUSlInit */
void func_ov03_0222FF68(void)
{
    data_02253A30 = func_ov03_0224BB24(sizeof(Ov03Focus), 4);
}

/* 0x0222FF48 DWCi_FOCUSlEnd */
void func_ov03_0222FF48(void)
{
    func_ov03_0222FD60();
    func_ov03_0224BAD4(&data_02253A30);
}

/* 0x0222FE8C DWCi_FOCUSlDisp */
void func_ov03_0222FE8C(s32 pair, s32 x0, s32 x1, s32 y)
{
    s32 i;

    func_ov03_0222FD60();
    for (i = 0; i < 2; i++) {
        data_02253A30->sprites[i] = func_ov03_0224A950(0, data_0224F81C[pair][i], 1);
        func_ov03_0224A358(data_02253A30->sprites[i], -1, 1);
    }
    func_ov03_0224A3CC(data_02253A30->sprites[0], -1, x0, y);
    func_ov03_0224A3CC(data_02253A30->sprites[1], -1, x1, y);
}

/* 0x0222FDA0 DWCi_FOCUSlDisp4 */
void func_ov03_0222FDA0(s32 x0, s32 x1, s32 y0, s32 y1)
{
    s32 cell = 6;
    s32 i;

    func_ov03_0222FD60();
    for (i = 0; i < 4; i++) {
        data_02253A30->sprites[i] = func_ov03_0224A950(0, cell, 1);
        func_ov03_0224A358(data_02253A30->sprites[i], -1, 1);
        cell++;
    }
    func_ov03_0224A3CC(data_02253A30->sprites[0], -1, x0, y0);
    func_ov03_0224A3CC(data_02253A30->sprites[1], -1, x1, y0);
    func_ov03_0224A3CC(data_02253A30->sprites[2], -1, x0, y1);
    func_ov03_0224A3CC(data_02253A30->sprites[3], -1, x1, y1);
}

/* 0x0222FD60 DWCi_FOCUSlDelete */
void func_ov03_0222FD60(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (data_02253A30->sprites[i] != 0) {
            func_ov03_0224A62C(data_02253A30->sprites[i]);
            data_02253A30->sprites[i] = 0;
        }
    }
}
