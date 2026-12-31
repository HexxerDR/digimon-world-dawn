/* ov03_0222f0a4: the small animated sprite of the Wi-Fi setup screen (anime.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "ov03_util.h"

typedef struct {
    Ov03Task *task;
    Ov03Oam *oam;
    u8 variant;
    u8 frame;
} Ov03Anime;

void func_ov03_0222F0A4(Ov03Task *task, void *arg);

const Ov03Point data_0224F790 = { 230, 139 };
const u8 data_0224F78C[3] = { 14, 4, 5 }; /* the palette of each variant */
Ov03Anime *data_022539E4;

/* 0x0222F1D8 DWCi_ANIMElInitEx */
void func_ov03_0222F1D8(s32 variant)
{
    data_022539E4 = func_ov03_0224BB24(sizeof(Ov03Anime), 4);
    data_022539E4->variant = variant;
    data_022539E4->oam = func_ov03_0224A998(0, 0x47);
    Ov03SetObjPriority(data_022539E4->oam, 1);
    Ov03SetObjMode(data_022539E4->oam, 0, data_0224F78C[variant]);
    Ov03SetObjPosition(data_022539E4->oam, data_0224F790.x, data_0224F790.y);
    data_022539E4->task = func_ov03_0224CD08(1, func_ov03_0222F0A4, 0, 120);
}

/* 0x0222F198 DWCi_ANIMElEnd */
void func_ov03_0222F198(void)
{
    func_ov03_0224CC48(1, data_022539E4->task);
    func_ov03_0224C4B8(data_022539E4->oam);
    func_ov03_0224BAD4(&data_022539E4);
}

/* 0x0222F0A4 taskAnime: eight cells, each for five frames */
void func_ov03_0222F0A4(Ov03Task *task, void *arg)
{
    s32 cell;

    data_022539E4->frame = sub_02000d40(data_022539E4->frame + 1, 40);
    cell = sub_02000d98(data_022539E4->frame, 5) + 0x47;
    func_ov03_0224A9D0(0, cell, data_022539E4->oam);
    Ov03SetObjPriority(data_022539E4->oam, 1);
    Ov03SetObjMode(data_022539E4->oam, 0, data_0224F78C[data_022539E4->variant]);
    Ov03SetObjPosition(data_022539E4->oam, data_0224F790.x, data_0224F790.y);
}
