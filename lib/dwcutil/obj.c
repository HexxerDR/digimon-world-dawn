/* ov03_0224c4a0: sprite tables of the Wi-Fi setup screen (obj.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "ov03_util.h"

/* one table per screen; the first 64 entries of each are handed out one by one, the VBlank task copies both */
typedef struct {
    Ov03Oam oam[2][128];
    Ov03Stack *freeOam[2];
    Ov03Task *task;
} Ov03OamBuf;

void func_ov03_0224C578(Ov03Task *task, void *arg);

Ov03OamBuf *data_02253BD0;

/* 0x0224C5C8 DWCi_OBJlInit */
void func_ov03_0224C5C8(void)
{
    s32 i;

    data_02253BD0 = func_ov03_0224BB48(sizeof(Ov03OamBuf), 4);
    sub_020074a4(0x200, data_02253BD0, sizeof(data_02253BD0->oam));
    for (i = 0; i < 2; i++) {
        data_02253BD0->freeOam[i] = func_ov03_0224AB98(64, data_02253BD0->oam[i], sizeof(Ov03Oam));
    }
    data_02253BD0->task = func_ov03_0224CD08(1, func_ov03_0224C578, 0, 200);
}

/* 0x0224C578 taskTransfer */
void func_ov03_0224C578(Ov03Task *task, void *arg)
{
    sub_02005ce4(data_02253BD0, sizeof(data_02253BD0->oam));
    sub_020035c4(data_02253BD0->oam[0], 0, sizeof(data_02253BD0->oam[0]));
    sub_0200355c(data_02253BD0->oam[1], 0, sizeof(data_02253BD0->oam[1]));
}

/* 0x0224C548 DWCi_OBJlEnd */
void func_ov03_0224C548(void)
{
    func_ov03_0224CC48(1, data_02253BD0->task);
    func_ov03_0224BAD4(&data_02253BD0);
}

/* 0x0224C504: takes a free entry and fills it */
Ov03Oam *func_ov03_0224C504(s32 screen, const Ov03Oam *src)
{
    Ov03Oam *r = func_ov03_0224AABC(data_02253BD0->freeOam[screen]);
    sub_0200748c(src, r, sizeof(Ov03Oam));
    return r;
}

/* 0x0224C4B8 DWCi_OBJlDelete */
void func_ov03_0224C4B8(Ov03Oam *p)
{
    s32 i = 0;
    p->attr01 = (p->attr01 & 0xc1fffcff) | 0x200;
    if (p >= data_02253BD0->oam[1]) {
        i = 1;
    }
    func_ov03_0224AB14(data_02253BD0->freeOam[i], p);
}

/* 0x0224C4A0 DWCi_OBJlGetOam */
Ov03Oam *func_ov03_0224C4A0(s32 screen, s32 index)
{
    return &data_02253BD0->oam[screen][index];
}
