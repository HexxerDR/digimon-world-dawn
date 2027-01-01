/* anime.c (ov03, 0x0222F0A4): the small animated sprite of the Wi-Fi setup screen (anime.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "ov03_util.h"

typedef struct {
    Ov03Task *task;
    Ov03Oam *oam;
    u8 variant;
    u8 frame;
} Ov03Anime;

void taskAnime(Ov03Task *task, void *arg);

/* 0x0224F790 */
const Ov03Point C_ANIME = { 230, 139 };
/* 0x0224F78C */
const u8 PLT_ANIME[3] = { 14, 4, 5 }; /* the palette of each variant */
/* 0x022539E4 */
Ov03Anime *MemAni;

/* 0x0222F1D8 DWCi_ANIMElInitEx */
void DWCi_ANIMElInitEx(s32 variant)
{
    MemAni = DWCi_HEAPlAllocEx(sizeof(Ov03Anime), 4);
    MemAni->variant = variant;
    MemAni->oam = DWCi_CEINlSetExObj(0, 0x47);
    Ov03SetObjPriority(MemAni->oam, 1);
    Ov03SetObjMode(MemAni->oam, 0, PLT_ANIME[variant]);
    Ov03SetObjPosition(MemAni->oam, C_ANIME.x, C_ANIME.y);
    MemAni->task = DWCi_TSKlForm(1, taskAnime, 0, 120);
}

/* 0x0222F198 DWCi_ANIMElEnd */
void DWCi_ANIMElEnd(void)
{
    DWCi_TSKlDeleteEx(1, MemAni->task);
    DWCi_OBJlDelete(MemAni->oam);
    DWCi_HEAPlFree_(&MemAni);
}

/* 0x0222F0A4 taskAnime: eight cells, each for five frames */
void taskAnime(Ov03Task *task, void *arg)
{
    s32 cell;

    MemAni->frame = FX_ModS32(MemAni->frame + 1, 40);
    cell = FX_DivS32(MemAni->frame, 5) + 0x47;
    DWCi_CEINlSet(0, cell, MemAni->oam);
    Ov03SetObjPriority(MemAni->oam, 1);
    Ov03SetObjMode(MemAni->oam, 0, PLT_ANIME[MemAni->variant]);
    Ov03SetObjPosition(MemAni->oam, C_ANIME.x, C_ANIME.y);
}
