/* icon.c (ov03, 0x02230108): the signal strength at the top right of the Wi-Fi setup screen (icon.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"

typedef struct {
    Ov03Oam *oam;
    Ov03Task *task;
    s8 set;
} Ov03Icon;

void taskRenew(Ov03Task *task, void *arg);

/* 0x0224F828 */
const u8 CN_ICON[2][4] = { { 0x18, 0x17, 0x16, 0x15 }, { 0x5f, 0x5e, 0x5d, 0x5c } }; /* the cell of each link level */
/* 0x0224F824 */
const Ov03Point icon_C_ICON = { 229, 38 };
/* 0x02253A38 */
Ov03Icon *MemIcon;

/* 0x02230224 DWCi_ICONlInit */
void DWCi_ICONlInit(s32 set)
{
    if (MemIcon != 0) {
        return;
    }
    MemIcon = DWCi_HEAPlAlloc(sizeof(Ov03Icon), 4);
    MemIcon->set = set;
    MemIcon->oam = DWCi_CEINlSetExObj(0, CN_ICON[set][0]);
    Ov03SetObjPosition(MemIcon->oam, icon_C_ICON.x, icon_C_ICON.y);
    Ov03SetObjPriority(MemIcon->oam, 2);
    MemIcon->task = DWCi_TSKlForm(0, taskRenew, 0, 120);
}

/* 0x022301D8 DWCi_ICONlEnd */
void DWCi_ICONlEnd(void)
{
    if (MemIcon != 0) {
        DWCi_TSKlDeleteEx(0, MemIcon->task);
        DWCi_OBJlDelete(MemIcon->oam);
        DWCi_HEAPlFree_(&MemIcon);
    }
}

/* 0x02230108 taskRenew: the interrupts are off while the link level is read */
void taskRenew(Ov03Task *task, void *arg)
{
    s32 level = 0;
    u16 ime = reg_OS_IME;

    reg_OS_IME = 0;
    if (WM_GetAllowedChannel() != 0x8000) {
        level = WM_GetLinkLevel();
    }
    (void)reg_OS_IME;
    reg_OS_IME = ime;
    DWCi_CEINlSet(0, CN_ICON[MemIcon->set][level], MemIcon->oam);
    Ov03SetObjPosition(MemIcon->oam, icon_C_ICON.x, icon_C_ICON.y);
    Ov03SetObjPriority(MemIcon->oam, 2);
}
