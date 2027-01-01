/* move.c: hands the connection settings to another console by DS Download Play, for the Wi-Fi setup screen (move.c of
 * Nintendo's DWC utility). Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/move.c for 0x022341B4, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"

/* the program that is sent */
typedef struct {
    char *program;
    u16 *name;
    u16 *introduction;
    char *iconChar;
    char *iconPalette;
    u32 gameId;
    u8 maxPlayers; /* 0x18: gets the language's digit, '1' for Japanese */
} Ov03MoveGame;

typedef struct {
    u8 context[0x1e280]; /* the download library's */
    u8 user[0x18]; /* 0x1e280: MBUserInfo, 0x16 bytes */
    Ov03MoveCallback callback; /* 0x1e298 */
    Ov03Task *task; /* 0x1e29c */
    u8 pending; /* 0x1e2a0: an event came while there was no callback */
    u8 ended; /* 0x1e2a1 */
} Ov03Move;

/* the download library */
const void *DWCi_GetChildInfo(void); /* DWCi_GetChildInfo */
void DWCi_MOVGetStatus(u8 *state, u8 *changed); /* DWCi_MOVGetStatus */
void DWCi_MOVFramework(void); /* DWCi_MOVFramework */
void DWCi_MOVStartDownloadandBootChild(void); /* DWCi_MOVStartDownloadandBootChild */
BOOL DWCi_MOVStartAdmitChild(void); /* DWCi_MOVStartAdmitChild */
BOOL DWCi_MOVFinalize(void); /* DWCi_MOVFinalize */
void DWCi_MOVInit(void *context, Ov03MoveGame *game); /* DWCi_MOVInit */

void move_taskEnd(Ov03Task *task, void *arg);
void taskFramework(Ov03Task *task, void *arg);

/* 0x0225088C */
Ov03MoveGame MOVDATA = {
    "dwc:/move/child.srl", 0, 0, "dwc:/move/banner.char", "dwc:/move/banner.plt", 0x159, 0,
};
/* 0x02253A74 */
Ov03Move *MemMov;

/* 0x02234518 DWCi_MOVlInit */
void DWCi_MOVlInit(Ov03MoveCallback callback)
{
    Ov03MoveGame game;

    MemMov = DWCi_HEAPlAlloc(sizeof(Ov03Move), 32);
    MemMov->callback = callback;
    MemMov->pending = FALSE;
    MemMov->ended = FALSE;
    game = MOVDATA;
    game.name = DWCi_MSGlGet(DWCiMsgCmn, 0);
    game.introduction = DWCi_MSGlGet(DWCiMsgCmn, 1);
    game.maxPlayers = DWCi_Language() + '1';
    DWCi_MOVInit(MemMov->context, &game);
    if (!DWCi_MOVStartAdmitChild()) {
        OS_Terminate();
    }
    MemMov->task = DWCi_TSKlForm(0, taskFramework, 0, 120);
}

/* 0x022344F8 DWCi_MOVlEnd */
void DWCi_MOVlEnd(void)
{
    DWCi_TSKlForm(0, move_taskEnd, 0, 120);
}

/* 0x022344BC taskEnd */
void move_taskEnd(Ov03Task *task, void *arg)
{
    if (DWCi_MOVFinalize()) {
        MemMov->ended = TRUE;
        DWCi_TSKlDelete(0, task);
    }
}

/* 0x022344A0 DWCi_MOVlIsEnd */
BOOL DWCi_MOVlIsEnd(void)
{
    return MemMov == 0;
}

/* 0x02234488 DWCi_MOVlChangeCallback */
void DWCi_MOVlChangeCallback(Ov03MoveCallback callback)
{
    MemMov->callback = callback;
}

/* 0x0223447C DWCi_MOVlAdmitChild */
void DWCi_MOVlAdmitChild(void)
{
    DWCi_MOVStartDownloadandBootChild();
}

/* 0x02234460 DWCi_MOVlGetChild */
const void *DWCi_MOVlGetChild(void)
{
    return MemMov->user;
}

/* the SDK's inline function over MIi_CpuCopy16 (mi.h); the ROM works out the target before the call that gives the source */
static inline void MI_CpuCopy16(const void *src, void *dest, u32 size)
{
    MIi_CpuCopy16(src, dest, size);
}

/* 0x022341B4 taskFramework: tells the callback what happened; the states are those of the SDK's Download Play example (public code) */
void taskFramework(Ov03Task *task, void *arg)
{
    u8 state;
    u8 changed;

    DWCi_MOVFramework();
    if (MemMov->pending && !MemMov->ended) {
        if (MemMov->callback == 0) {
            return;
        }
        MemMov->callback(OV03_MOVE_ENTERED);
        return;
    }
    DWCi_MOVGetStatus(&state, &changed);
    switch (state) {
    case 5: /* a child has entered */
        if (!changed) {
            return;
        }
        MI_CpuCopy16(DWCi_GetChildInfo(), MemMov->user, 0x16);
        if (MemMov->callback != 0) {
            MemMov->callback(OV03_MOVE_ENTERED);
            return;
        }
        MemMov->pending = TRUE;
        return;
    case 13: /* the child has left */
        if (!changed) {
            return;
        }
        if (MemMov->callback != 0) {
            MemMov->callback(OV03_MOVE_CHILD_LEFT);
            return;
        }
        MemMov->pending = TRUE;
        return;
    case 20: /* the connection has ended */
    case 23:
        if (!changed) {
            return;
        }
        if (MemMov->callback != 0) {
            MemMov->callback(OV03_MOVE_ENDED);
            return;
        }
        MemMov->pending = TRUE;
        return;
    case 26: /* cancelled or an error */
    case 29:
        if (!changed) {
            return;
        }
        if (MemMov->callback != 0) {
            MemMov->callback(OV03_MOVE_FAILED);
            return;
        }
        MemMov->pending = TRUE;
        return;
    case 12: /* sent */
        if (!changed) {
            return;
        }
        if (MemMov->callback != 0) {
            MemMov->callback(OV03_MOVE_DONE);
            return;
        }
        MemMov->pending = TRUE;
        return;
    case 34: /* all over */
        DWCi_TSKlDelete(0, task);
        DWCi_HEAPlFree_(&MemMov);
        return;
    case 1: /* ready, starting, waiting for a child */
    case 2:
    case 3:
    case 4:
    default:
        return;
    }
}
