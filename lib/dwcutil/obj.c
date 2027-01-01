/* obj.c (ov03, 0x0224C4A0): sprite tables of the Wi-Fi setup screen (obj.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"

/* one table per screen; the first 64 entries of each are handed out one by one, the VBlank task copies both */
typedef struct {
    Ov03Oam oam[2][128];
    Ov03Stack *freeOam[2];
    Ov03Task *task;
} Ov03OamBuf;

void taskTransfer(Ov03Task *task, void *arg);

/* 0x02253BD0 */
Ov03OamBuf *MemObj;

/* 0x0224C5C8 DWCi_OBJlInit */
void DWCi_OBJlInit(void)
{
    s32 i;

    MemObj = DWCi_HEAPlAlloc(sizeof(Ov03OamBuf), 4);
    MIi_CpuClearFast(0x200, MemObj, sizeof(MemObj->oam));
    for (i = 0; i < 2; i++) {
        MemObj->freeOam[i] = DWCi_QUElFormEx(64, MemObj->oam[i], sizeof(Ov03Oam));
    }
    MemObj->task = DWCi_TSKlForm(1, taskTransfer, 0, 200);
}

/* 0x0224C578 taskTransfer */
void taskTransfer(Ov03Task *task, void *arg)
{
    DC_FlushRange(MemObj, sizeof(MemObj->oam));
    GX_LoadOAM(MemObj->oam[0], 0, sizeof(MemObj->oam[0]));
    GXS_LoadOAM(MemObj->oam[1], 0, sizeof(MemObj->oam[1]));
}

/* 0x0224C548 DWCi_OBJlEnd */
void DWCi_OBJlEnd(void)
{
    DWCi_TSKlDeleteEx(1, MemObj->task);
    DWCi_HEAPlFree_(&MemObj);
}

/* 0x0224C504 DWCi_OBJlFormGx: takes a free entry and fills it */
Ov03Oam *DWCi_OBJlFormGx(s32 screen, const Ov03Oam *src)
{
    Ov03Oam *r = DWCi_QUElPopBack(MemObj->freeOam[screen]);
    MIi_CpuCopy32(src, r, sizeof(Ov03Oam));
    return r;
}

/* 0x0224C4B8 DWCi_OBJlDelete */
void DWCi_OBJlDelete(Ov03Oam *p)
{
    s32 i = 0;
    p->attr01 = (p->attr01 & 0xc1fffcff) | 0x200;
    if (p >= MemObj->oam[1]) {
        i = 1;
    }
    DWCi_QUElPushBack(MemObj->freeOam[i], p);
}

/* 0x0224C4A0 DWCi_OBJlGetOam */
Ov03Oam *DWCi_OBJlGetOam(s32 screen, s32 index)
{
    return &MemObj->oam[screen][index];
}
