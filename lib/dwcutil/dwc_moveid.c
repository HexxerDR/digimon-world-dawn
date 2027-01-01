/* dwc_moveid.c (ov03, 0x02248E9C): hands the Wi-Fi settings to another console: sends it the program by DS Download Play, connects to that program and
 * shares the settings with it (dwc_moveid.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define TIMEOUT 30 /* frames until the wireless is asked whether it has ended */
#define STEPS 36
#define FRAME_AREA 0x100

/* 0x02253B8C */
Ov03MoveWork *dwc_moveid_wk;

u16 Parent_get_child_data_kind(void);
void Parent_data_receive_progress(void);
void Parent_StepDataShare(u16 code, u16 step, const void *data);
void Parent_InitDataShare(void);
BOOL JudgeConnectableChild(Ov03StartParentCallback *cb);
BOOL _DWCi_MOVEnd(void);
void _DWCi_MOV_EraseFlashData(void);
void _DWCi_MOV_MovUserID(void);
void _DWCi_MOV_ReadyMovUserID(void);
void _DWCi_MOV_WaitandDownloadandBoot_Child(void);
void _DWCi_MOVStartWaitChild(void);
void _DWCi_MOVSearchChannel(void);
void _DWCi_MOVPrepare(void);

/* 0x02249D80 DWCi_MOVInit */
void DWCi_MOVInit(Ov03MoveContext *context, const Ov03MoveGame *game)
{
    dwc_moveid_wk = &context->move;
    DWCi_MOV_MBP_MemInit(&context->mbp);
    dwc_moveid_wk->tgid = 0;
    dwc_moveid_wk->channel = 0;
    dwc_moveid_wk->state = OV03_FLOW_READY;
    dwc_moveid_wk->lastState = OV03_FLOW_READY;
    dwc_moveid_wk->timer = 0;
    Parent_InitDataShare();
    dwc_moveid_wk->registry.romFilePath = game->program;
    dwc_moveid_wk->registry.gameName = game->name;
    dwc_moveid_wk->registry.gameIntroduction = game->introduction;
    dwc_moveid_wk->registry.iconCharPath = game->iconChar;
    dwc_moveid_wk->registry.iconPalettePath = game->iconPalette;
    dwc_moveid_wk->registry.ggid = game->gameId;
    dwc_moveid_wk->language = game->maxPlayers;
    dwc_moveid_wk->registry.maxPlayers = 2;
    OS_GetTick(); /* the original reads the time before and after and does not use it */
    DWCi_BACKUPlRead(dwc_moveid_wk->pages);
    OS_GetTick();
    dwc_moveid_wk->settings = DWCi_SETTINGlGetMemMap();
}

/* 0x02249C68 DWCi_MOVFinalize */
BOOL DWCi_MOVFinalize(void)
{
    u8 state = dwc_moveid_wk->state;

    if (state == OV03_FLOW_READY || state == OV03_FLOW_ENDED_WIRELESS || state == OV03_FLOW_ENDED_PEER ||
        state == OV03_FLOW_ENDED_CANCEL || state == OV03_FLOW_ENDED_ERROR) {
        dwc_moveid_wk->state = OV03_FLOW_ENDED;
        dwc_moveid_wk->request = OV03_FLOW_REQUEST_NONE;
        return 1;
    }
    if (state == OV03_FLOW_ENTRY || state == OV03_FLOW_CHILD_ENTERED || state == OV03_FLOW_SENDING ||
        state == OV03_FLOW_CHILD_LEFT) {
        if (state == OV03_FLOW_ENTRY && dwc_moveid_wk->entryFrames < 6) {
            return 0;
        }
        MB_EndToIdle();
        dwc_moveid_wk->state = OV03_FLOW_END_PARENT;
        dwc_moveid_wk->request = OV03_FLOW_REQUEST_END;
        return 1;
    }
    if (state == OV03_FLOW_CONNECT_PEER || state == OV03_FLOW_CONNECT_ASKED) {
        dwc_moveid_wk->state = OV03_FLOW_END_CONNECT;
        return 1;
    }
    if (state == OV03_FLOW_DONE) {
        dwc_moveid_wk->state = OV03_FLOW_ENDED;
        return 1;
    }
    /* The ROM tests state 2 here although both ways return 0 (cmp #2; moveq r0, #0; movne r0, #0), and an
       older release of this library has the same test. The goto is a guess: it keeps the test, but nothing
       shows how the original wrote it. */
    if (state != OV03_FLOW_START_WIRELESS) {
        goto fail;
    }
    return 0;
fail:
    return 0;
}

/* 0x02249BE0 _DWCi_MOVPrepare */
void _DWCi_MOVPrepare(void)
{
    DWCi_MOV_WH_SetGgid(dwc_moveid_wk->registry.ggid);
    dwc_moveid_wk->state = OV03_FLOW_READY;
    dwc_moveid_wk->tgid = WM_GetNextTgid();
    MI_CpuCopy8(dwc_moveid_wk->settings, dwc_moveid_wk->firstData, sizeof(dwc_moveid_wk->firstData));
    dwc_moveid_wk->answered = 0;
    dwc_moveid_wk->silence = 0;
    dwc_moveid_wk->tgid++;
}

/* 0x02249B80 DWCi_MOVStartAdmitChild */
BOOL DWCi_MOVStartAdmitChild(void)
{
    if (dwc_moveid_wk->state == OV03_FLOW_READY || dwc_moveid_wk->state == OV03_FLOW_ENDED_CANCEL ||
        dwc_moveid_wk->state == OV03_FLOW_ENDED_ERROR) {
        _DWCi_MOVPrepare();
        DWCi_MOV_WH_Initialize();
        dwc_moveid_wk->state = OV03_FLOW_START_WIRELESS;
        return 1;
    }
    return 0;
}

/* 0x02249B40 DWCi_MOVStartDownloadandBootChild */
BOOL DWCi_MOVStartDownloadandBootChild(void)
{
    if (dwc_moveid_wk->state == OV03_FLOW_CHILD_ENTERED) {
        dwc_moveid_wk->state = OV03_FLOW_SENDING;
        DWCi_MOV_MBP_StartDownloadAll();
        return 1;
    }
    return 0;
}

/* 0x02249724 DWCi_MOVFramework (public code, no C of ours): one state for each frame */
void DWCi_MOVFramework(void)
{
    switch (dwc_moveid_wk->state) {
    case OV03_FLOW_READY:
        if (dwc_moveid_wk->request == OV03_FLOW_REQUEST_RESTART) {
            dwc_moveid_wk->request = OV03_FLOW_REQUEST_NONE;
            DWCi_MOVStartAdmitChild();
        } else if (dwc_moveid_wk->request == OV03_FLOW_REQUEST_END) {
            dwc_moveid_wk->request = OV03_FLOW_REQUEST_NONE;
            dwc_moveid_wk->state = OV03_FLOW_ENDED;
        }
        break;
    case OV03_FLOW_START_WIRELESS:
        _DWCi_MOVSearchChannel();
        break;
    case OV03_FLOW_INIT_PARENT:
        _DWCi_MOVStartWaitChild();
        dwc_moveid_wk->state = OV03_FLOW_ENTRY;
        break;
    case OV03_FLOW_ENTRY:
        dwc_moveid_wk->entryFrames++;
        _DWCi_MOV_WaitandDownloadandBoot_Child();
        break;
    case OV03_FLOW_CHILD_ENTERED:
    case OV03_FLOW_SENDING:
        _DWCi_MOV_WaitandDownloadandBoot_Child();
        break;
    case OV03_FLOW_START_CONNECT:
        _DWCi_MOV_ReadyMovUserID();
        break;
    case OV03_FLOW_CONNECT:
    case OV03_FLOW_CONNECT_PEER:
    case OV03_FLOW_CONNECT_ASKED:
        _DWCi_MOV_MovUserID();
        break;
    case OV03_FLOW_PEER_DONE:
        _DWCi_MOV_EraseFlashData();
        break;
    case OV03_FLOW_END_PARENT:
        dwc_moveid_wk->timer = 0;
        dwc_moveid_wk->state = OV03_FLOW_WAIT_END_PARENT;
        break;
    case OV03_FLOW_WAIT_END_PARENT:
        if (dwc_moveid_wk->timer++ > TIMEOUT) {
            _DWCi_MOVEnd();
        }
        break;
    case OV03_FLOW_SENT:
        MB_EndToIdle();
        dwc_moveid_wk->timer = 0;
        dwc_moveid_wk->state = OV03_FLOW_WAIT_END_PEER;
        break;
    case OV03_FLOW_WAIT_END_WIRELESS:
        if (dwc_moveid_wk->timer++ > TIMEOUT && DWCi_MOV_WH_GetSystemState() == OV03_WH_IDLE) {
            DWCi_MOV_WH_End();
            dwc_moveid_wk->state = OV03_FLOW_ENDED_WIRELESS;
        }
        break;
    case OV03_FLOW_PEER_END:
        DWCi_MOV_WH_Finalize();
        dwc_moveid_wk->timer = 0;
        dwc_moveid_wk->state = OV03_FLOW_WAIT_END_PEER;
        break;
    case OV03_FLOW_WAIT_END_PEER:
        if (dwc_moveid_wk->timer++ > TIMEOUT && DWCi_MOV_WH_GetSystemState() == OV03_WH_IDLE) {
            DWCi_MOV_WH_End();
            dwc_moveid_wk->state = OV03_FLOW_ENDED_PEER;
        }
        break;
    case OV03_FLOW_PEER_CANCEL:
        DWCi_MOV_WH_Finalize();
        dwc_moveid_wk->timer = 0;
        dwc_moveid_wk->state = OV03_FLOW_WAIT_END_CANCEL;
        break;
    case OV03_FLOW_WAIT_END_CANCEL:
        if (dwc_moveid_wk->timer++ > TIMEOUT && DWCi_MOV_WH_GetSystemState() == OV03_WH_IDLE) {
            DWCi_MOV_WH_End();
            dwc_moveid_wk->state = OV03_FLOW_ENDED_CANCEL;
        }
        break;
    case OV03_FLOW_ERROR:
        DWCi_MOV_WH_Finalize();
        dwc_moveid_wk->timer = 0;
        dwc_moveid_wk->state = OV03_FLOW_WAIT_END_ERROR;
        break;
    case OV03_FLOW_WAIT_END_ERROR:
        if (dwc_moveid_wk->timer++ > TIMEOUT) {
            if (DWCi_MOV_WH_GetSystemState() == OV03_WH_IDLE) {
                DWCi_MOV_WH_End();
                dwc_moveid_wk->state = OV03_FLOW_ENDED_ERROR;
            } else if (dwc_moveid_wk->timer % TIMEOUT == 1 && dwc_moveid_wk->timer > 55) {
                DWCi_MOV_WH_Finalize();
            }
        }
        break;
    case OV03_FLOW_END_CONNECT:
        DWCi_MOV_WH_Finalize();
        dwc_moveid_wk->timer = 0;
        dwc_moveid_wk->state = OV03_FLOW_WAIT_END_CONNECT;
        break;
    case OV03_FLOW_WAIT_END_CONNECT:
        if (dwc_moveid_wk->timer++ > TIMEOUT && DWCi_MOV_WH_GetSystemState() == OV03_WH_IDLE) {
            DWCi_MOV_WH_End();
            dwc_moveid_wk->state = OV03_FLOW_ENDED;
        }
        break;
    case OV03_FLOW_DISCONNECT:
        DWCi_MOV_WH_Finalize();
        break;
    case OV03_FLOW_ENDED:
        break;
    }
}

/* 0x022496DC DWCi_MOVGetStatus */
void DWCi_MOVGetStatus(u8 *state, u8 *changed)
{
    *state = dwc_moveid_wk->state;
    if (dwc_moveid_wk->state != dwc_moveid_wk->lastState) {
        *changed = 1;
    } else {
        *changed = 0;
    }
    dwc_moveid_wk->lastState = dwc_moveid_wk->state;
}

/* 0x022496CC DWCi_GetChildInfo */
const Ov03MbUser *DWCi_GetChildInfo(void)
{
    return MB_CommGetChildUser(1);
}

/* 0x0224960C _DWCi_MOVSearchChannel */
void _DWCi_MOVSearchChannel(void)
{
    switch (DWCi_MOV_WH_GetSystemState()) {
    case OV03_WH_IDLE:
        DWCi_MOV_WH_StartMeasureChannel();
        break;
    case OV03_WH_MEASURECHANNEL:
        dwc_moveid_wk->channel = DWCi_MOV_WH_GetMeasureChannel();
        dwc_moveid_wk->entryFrames = 0;
        dwc_moveid_wk->state = OV03_FLOW_INIT_PARENT;
        break;
    case OV03_WH_STOP:
        dwc_moveid_wk->entryFrames = 0;
        dwc_moveid_wk->state = OV03_FLOW_INIT_PARENT;
        break;
    case OV03_WH_ERROR:
        DWCi_MOV_WH_Reset();
        break;
    case OV03_WH_BUSY:
        break;
    default:
        OS_Terminate();
        break;
    }
}

/* 0x022495E8 _DWCi_MOVStartWaitChild */
void _DWCi_MOVStartWaitChild(void)
{
    DWCi_MOV_MBP_Init(dwc_moveid_wk->registry.ggid, dwc_moveid_wk->tgid);
}

/* 0x022493FC _DWCi_MOV_WaitandDownloadandBoot_Child (public code, no C of ours) */
void _DWCi_MOV_WaitandDownloadandBoot_Child(void)
{
    switch (DWCi_MOV_MBP_GetState()) {
    case OV03_MBP_IDLE:
        DWCi_MOV_MBP_Start(&dwc_moveid_wk->registry, dwc_moveid_wk->channel);
        break;
    case OV03_MBP_ENTRY:
        if (DWCi_MOV_MBP_GetChildBmp(OV03_MBP_BMP_ENTRY)) {
            dwc_moveid_wk->state = OV03_FLOW_CHILD_ENTERED;
        } else if (DWCi_MOV_MBP_GetChildBmp(OV03_MBP_BMP_DOWNLOAD) || DWCi_MOV_MBP_GetChildBmp(OV03_MBP_BMP_BOOTABLE)) {
            dwc_moveid_wk->state = OV03_FLOW_SENDING;
        } else if (dwc_moveid_wk->state == OV03_FLOW_CHILD_ENTERED && !DWCi_MOV_MBP_GetChildBmp(OV03_MBP_BMP_ENTRY)) {
            dwc_moveid_wk->state = OV03_FLOW_CHILD_LEFT;
        }
        break;
    case OV03_MBP_SENDING:
        if (DWCi_MOV_MBP_IsBootableAll()) {
            DWCi_MOV_MBP_StartRebootAll();
        } else if ((dwc_moveid_wk->state == OV03_FLOW_SENDING || dwc_moveid_wk->state == OV03_FLOW_START_CONNECT) &&
                   !DWCi_MOV_MBP_GetChildBmp(OV03_MBP_BMP_DOWNLOAD)) {
            dwc_moveid_wk->state = OV03_FLOW_SENT;
        }
        break;
    case OV03_MBP_COMPLETE:
        dwc_moveid_wk->state = OV03_FLOW_START_CONNECT;
        break;
    case OV03_MBP_ERROR:
        DWCi_MOV_MBP_Cancel();
        dwc_moveid_wk->state = OV03_FLOW_READY;
        break;
    case OV03_MBP_STOP:
        switch (DWCi_MOV_WH_GetSystemState()) {
        case OV03_WH_IDLE:
            DWCi_MOV_WH_End();
            break;
        case OV03_WH_STOP:
            dwc_moveid_wk->state = OV03_FLOW_FAILED;
            break;
        case OV03_WH_BUSY:
            break;
        default:
            dwc_moveid_wk->state = OV03_FLOW_FAILED;
            break;
        }
        break;
    }
}

/* 0x022493C8 _DWCi_MOV_ReadyMovUserID */
void _DWCi_MOV_ReadyMovUserID(void)
{
    Parent_InitDataShare();
    DWCi_MOV_WH_SetJudgeAcceptFunc(JudgeConnectableChild);
    dwc_moveid_wk->state = OV03_FLOW_CONNECT;
}

/* 0x022491DC _DWCi_MOV_MovUserID (public code, no C of ours): goes on by the code that the other console sends */
void _DWCi_MOV_MovUserID(void)
{
    switch (DWCi_MOV_WH_GetSystemState()) {
    case OV03_WH_IDLE:
        DWCi_MOV_WH_ParentConnect(OV03_WH_DS_PARENT, dwc_moveid_wk->tgid + 1, dwc_moveid_wk->channel);
        break;
    case OV03_WH_CONNECTED:
    case OV03_WH_DATASHARING:
    case OV03_WH_KEYSHARING:
        Parent_StepDataShare(0, dwc_moveid_wk->step, (u8 *)dwc_moveid_wk->settings + dwc_moveid_wk->step % 16 * 0x40);
        Parent_data_receive_progress();
        if (dwc_moveid_wk->state == OV03_FLOW_ERROR) {
            break;
        }
        if (dwc_moveid_wk->silence > 480) {
            dwc_moveid_wk->state = OV03_FLOW_ERROR;
            break;
        }
        if (Parent_get_child_data_kind() == 0x10 || Parent_get_child_data_kind() == 0x20) {
            Parent_get_child_data_kind(); /* the original reads it once more and does not use it */
            dwc_moveid_wk->state = OV03_FLOW_CONNECT_ASKED;
        } else if (Parent_get_child_data_kind() == 0x40) {
            dwc_moveid_wk->state = OV03_FLOW_PEER_DONE;
        } else if (Parent_get_child_data_kind() == 0xff) {
            dwc_moveid_wk->state = OV03_FLOW_ERROR;
        } else if (Parent_get_child_data_kind() == 0x50) {
            dwc_moveid_wk->state = OV03_FLOW_PEER_END;
        } else if (Parent_get_child_data_kind() == 0x60) {
            dwc_moveid_wk->state = OV03_FLOW_PEER_CANCEL;
        } else if (Parent_get_child_data_kind() == 0x70) {
            dwc_moveid_wk->state = OV03_FLOW_ERROR;
        } else if (Parent_get_child_data_kind() == 0) {
            dwc_moveid_wk->state = OV03_FLOW_CONNECT;
        } else if (Parent_get_child_data_kind() == 0xbd) {
            dwc_moveid_wk->state = OV03_FLOW_CONNECT_PEER;
        } else {
            dwc_moveid_wk->state = OV03_FLOW_FAILED;
        }
        break;
    }
}

/* 0x022491C4 _DWCi_MOV_EraseFlashData */
void _DWCi_MOV_EraseFlashData(void)
{
    dwc_moveid_wk->state = OV03_FLOW_DONE;
}

/* 0x02249188 _DWCi_MOVEnd */
BOOL _DWCi_MOVEnd(void)
{
    if (DWCi_MOV_WH_GetSystemState() == OV03_WH_IDLE) {
        DWCi_MOV_WH_End();
        dwc_moveid_wk->state = OV03_FLOW_READY;
        return 1;
    }
    return 0;
}

/* 0x0224914C JudgeConnectableChild: only the console that got the program */
BOOL JudgeConnectableChild(Ov03StartParentCallback *cb)
{
    u16 playerNo = DWCi_MOV_MBP_GetPlayerNo(cb->mac);

    if (playerNo == 0) {
        return 0;
    }
    dwc_moveid_wk->children[playerNo - 1] = DWCi_MOV_MBP_GetChildInfo(playerNo);
    return 1;
}

/* 0x02249100 Parent_InitDataShare */
void Parent_InitDataShare(void)
{
    MI_CpuFill8(dwc_moveid_wk->received.raw, 0, FRAME_AREA);
    MI_CpuFill8(&dwc_moveid_wk->sendFrame, 0, FRAME_AREA);
    dwc_moveid_wk->sendFramep = &dwc_moveid_wk->sendFrame;
}

/* 0x02248FA4 Parent_StepDataShare */
void Parent_StepDataShare(u16 code, u16 step, const void *data)
{
    u16 i;

    if (dwc_moveid_wk->answered == 1) {
        dwc_moveid_wk->sendFramep->code = code;
        dwc_moveid_wk->sendFramep->step = step;
        MI_CpuCopy8(data, dwc_moveid_wk->sendFramep->data, sizeof(dwc_moveid_wk->sendFramep->data));
    } else {
        dwc_moveid_wk->silence++;
        dwc_moveid_wk->sendFramep->code = 0xbc;
        dwc_moveid_wk->sendFramep->data[0] = dwc_moveid_wk->language;
    }
    if (DWCi_MOV_WH_GetSystemState() != OV03_WH_DATASHARING) {
        return;
    }
    if (!DWCi_MOV_WH_StepDS(&dwc_moveid_wk->sendFrame)) {
        dwc_moveid_wk->silence += 4;
        return;
    }
    if (dwc_moveid_wk->answered == 0) {
        dwc_moveid_wk->silence++;
    } else {
        dwc_moveid_wk->silence = 0;
        if (DWCi_MOV_WH_GetBitmap() != 3) {
            dwc_moveid_wk->state = OV03_FLOW_ERROR;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        u16 *shared = DWCi_MOV_WH_GetSharedDataAdr(i);

        if (shared != 0) {
            MI_CpuCopy8(shared, &dwc_moveid_wk->received.frames[i], sizeof(Ov03MoveFrame));
            dwc_moveid_wk->hasFrame[i] = 1;
        } else {
            dwc_moveid_wk->hasFrame[i] = 0;
        }
    }
}

/* 0x02248EB4 Parent_data_receive_progress: only console 1 is looked at */
void Parent_data_receive_progress(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        if (dwc_moveid_wk->hasFrame[i] != 0) {
            /* over the bytes: the ROM works out the start of the area first, then the frame in it (0x02248EEC) */
            Ov03MoveFrame *frame = (Ov03MoveFrame *)&dwc_moveid_wk->received.raw[i * sizeof(Ov03MoveFrame)];

            if (i == 1) {
                if (dwc_moveid_wk->answered == 1) {
                    if (frame->code != 0x10) {
                        return;
                    }
                    dwc_moveid_wk->goOnCount++;
                    if (!(dwc_moveid_wk->goOnCount & 1)) {
                        dwc_moveid_wk->step++;
                        if (dwc_moveid_wk->step >= STEPS) {
                            dwc_moveid_wk->step = 0;
                        }
                    }
                } else {
                    dwc_moveid_wk->childCode = 0xbc;
                    if (frame->code == 0xbd) {
                        dwc_moveid_wk->answered = 1;
                        dwc_moveid_wk->step = 0;
                        dwc_moveid_wk->goOnCount = 0;
                    }
                }
            }
        }
    }
}

/* 0x02248E9C Parent_get_child_data_kind */
u16 Parent_get_child_data_kind(void)
{
    return dwc_moveid_wk->received.frames[1].code;
}
