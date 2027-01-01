/* headline.c (ov03, 0x0222FF90): the highlight on BG 1 of the main screen of the Wi-Fi setup (headline.c of Nintendo's DWC utility). Our own C.
 * One of 20 screens of the highlight's characters is copied into a buffer and loaded at the next VBlank.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"

#define SCREEN_SIZE 0xc0

void headline_taskLoad(Ov03Task *task, void *arg);

/* 0x02250600 */
char *headline_FILE_NAME[20] = {
    "char/jb2HlWiFi.nsc.l",
    "char/jb2HlAp.nsc.l",
    "char/jb3HlList1.nsc.l",
    "char/jb3HlList2.nsc.l",
    "char/jb3HlList3.nsc.l",
    "char/jb4HlSet1.nsc.l",
    "char/jb4HlSet2.nsc.l",
    "char/jb4HlSet3.nsc.l",
    "char/jb4HlUsb.nsc.l",
    "char/jb4HlSsid.nsc.l",
    "char/jb4HlWep.nsc.l",
    "char/jb4HlIp.nsc.l",
    "char/jb4HlMask.nsc.l",
    "char/jb4HlGateway.nsc.l",
    "char/jb4HlDns0.nsc.l",
    "char/jb4HlDns1.nsc.l",
    "char/jb5HlOption.nsc.l",
    "char/jb5HlInfo.nsc.l",
    "char/jb5HlErase.nsc.l",
    "char/jb5HlMove.nsc.l",
};
/* 0x02253A34 */
void *headline_Buffer; /* the buffer */

/* 0x02230080 DWCi_HLlInit */
void DWCi_HLlInit(void)
{
    headline_Buffer = DWCi_HEAPlAlloc(SCREEN_SIZE, 4);
    DWCi_CMNlLoadResource("char/jbBgHl.ncg.l", GX_LoadBG1Char);
    switch (DWCi_Entry()) {
    case 0:
        DWCi_CMNlLoadResource(headline_FILE_NAME[0], GX_LoadBG1Scr);
        break;
    case 1:
        DWCi_CMNlLoadResource(headline_FILE_NAME[1], GX_LoadBG1Scr);
        break;
    }
}

/* 0x0223006C DWCi_HLlEnd */
void DWCi_HLlEnd(void)
{
    DWCi_HEAPlFree_(&headline_Buffer);
}

/* 0x02230010 DWCi_HLlLoad */
void DWCi_HLlLoad(s32 index)
{
    void *data = DWCi_ARClReadEx(DWCi_Char(headline_FILE_NAME[index]), 0, 4);

    MIi_CpuCopyFast(data, headline_Buffer, SCREEN_SIZE);
    DWCi_ARClRelease(data);
    DWCi_TSKlForm(1, headline_taskLoad, 0, 120);
}

/* 0x0222FFF0 DWCi_HLlLoadSet */
void DWCi_HLlLoadSet(void)
{
    DWCi_HLlLoad(DWCi_SETTIGNlGet()->index + 5);
}

/* 0x0222FFD0 DWCi_HLlLoadList */
void DWCi_HLlLoadList(void)
{
    DWCi_HLlLoad(DWCi_SETTIGNlGet()->index + 2);
}

/* 0x0222FF90 taskLoad */
void headline_taskLoad(Ov03Task *task, void *arg)
{
    DC_FlushRange(headline_Buffer, SCREEN_SIZE);
    GX_LoadBG1Scr(headline_Buffer, 0, SCREEN_SIZE);
    DWCi_TSKlDelete(1, task);
}
