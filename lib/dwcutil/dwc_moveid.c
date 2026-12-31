/* ov03_02248e9c: hands the Wi-Fi settings to another console: sends it the program by DS Download Play, connects to that program and
 * shares the settings with it (dwc_moveid.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_h.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define TIMEOUT 30 /* frames until the wireless is asked whether it has ended */
#define STEPS 36
#define FRAME_AREA 0x100

Ov03MoveWork *data_02253B8C;

u16 func_ov03_02248E9C(void);
void func_ov03_02248EB4(void);
void func_ov03_02248FA4(u16 code, u16 step, const void *data);
void func_ov03_02249100(void);
BOOL func_ov03_0224914C(Ov03StartParentCallback *cb);
BOOL func_ov03_02249188(void);
void func_ov03_022491C4(void);
void func_ov03_022491DC(void);
void func_ov03_022493C8(void);
void func_ov03_022493FC(void);
void func_ov03_022495E8(void);
void func_ov03_0224960C(void);
void func_ov03_02249BE0(void);

/* 0x02249D80 DWCi_MOVInit */
void func_ov03_02249D80(Ov03MoveContext *context, const Ov03MoveGame *game)
{
    data_02253B8C = &context->move;
    func_ov03_02247A54(&context->mbp);
    data_02253B8C->tgid = 0;
    data_02253B8C->channel = 0;
    data_02253B8C->state = OV03_FLOW_READY;
    data_02253B8C->lastState = OV03_FLOW_READY;
    data_02253B8C->timer = 0;
    func_ov03_02249100();
    data_02253B8C->registry.romFilePath = game->program;
    data_02253B8C->registry.gameName = game->name;
    data_02253B8C->registry.gameIntroduction = game->introduction;
    data_02253B8C->registry.iconCharPath = game->iconChar;
    data_02253B8C->registry.iconPalettePath = game->iconPalette;
    data_02253B8C->registry.ggid = game->gameId;
    data_02253B8C->language = game->maxPlayers;
    data_02253B8C->registry.maxPlayers = 2;
    sub_02006490(); /* the original reads the time before and after and does not use it */
    sub_020a9810(data_02253B8C->pages);
    sub_02006490();
    data_02253B8C->settings = func_ov03_02244440();
}

/* 0x02249C68 DWCi_MOVFinalize */
BOOL func_ov03_02249C68(void)
{
    u8 state = data_02253B8C->state;

    if (state == OV03_FLOW_READY || state == OV03_FLOW_ENDED_WIRELESS || state == OV03_FLOW_ENDED_PEER ||
        state == OV03_FLOW_ENDED_CANCEL || state == OV03_FLOW_ENDED_ERROR) {
        data_02253B8C->state = OV03_FLOW_ENDED;
        data_02253B8C->request = OV03_FLOW_REQUEST_NONE;
        return 1;
    }
    if (state == OV03_FLOW_ENTRY || state == OV03_FLOW_CHILD_ENTERED || state == OV03_FLOW_SENDING ||
        state == OV03_FLOW_CHILD_LEFT) {
        if (state == OV03_FLOW_ENTRY && data_02253B8C->entryFrames < 6) {
            return 0;
        }
        sub_020165b4();
        data_02253B8C->state = OV03_FLOW_END_PARENT;
        data_02253B8C->request = OV03_FLOW_REQUEST_END;
        return 1;
    }
    if (state == OV03_FLOW_CONNECT_PEER || state == OV03_FLOW_CONNECT_ASKED) {
        data_02253B8C->state = OV03_FLOW_END_CONNECT;
        return 1;
    }
    if (state == OV03_FLOW_DONE) {
        data_02253B8C->state = OV03_FLOW_ENDED;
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
void func_ov03_02249BE0(void)
{
    func_ov03_0224847C(data_02253B8C->registry.ggid);
    data_02253B8C->state = OV03_FLOW_READY;
    data_02253B8C->tgid = sub_02010cec();
    sub_020075bc(data_02253B8C->settings, data_02253B8C->firstData, sizeof(data_02253B8C->firstData));
    data_02253B8C->answered = 0;
    data_02253B8C->silence = 0;
    data_02253B8C->tgid++;
}

/* 0x02249B80 DWCi_MOVStartAdmitChild */
BOOL func_ov03_02249B80(void)
{
    if (data_02253B8C->state == OV03_FLOW_READY || data_02253B8C->state == OV03_FLOW_ENDED_CANCEL ||
        data_02253B8C->state == OV03_FLOW_ENDED_ERROR) {
        func_ov03_02249BE0();
        func_ov03_02247FD4();
        data_02253B8C->state = OV03_FLOW_START_WIRELESS;
        return 1;
    }
    return 0;
}

/* 0x02249B40 DWCi_MOVStartDownloadandBootChild */
BOOL func_ov03_02249B40(void)
{
    if (data_02253B8C->state == OV03_FLOW_CHILD_ENTERED) {
        data_02253B8C->state = OV03_FLOW_SENDING;
        func_ov03_022474AC();
        return 1;
    }
    return 0;
}

/* 0x02249724 DWCi_MOVFramework (public code, no C of ours): one state for each frame */
void func_ov03_02249724(void)
{
    switch (data_02253B8C->state) {
    case OV03_FLOW_READY:
        if (data_02253B8C->request == OV03_FLOW_REQUEST_RESTART) {
            data_02253B8C->request = OV03_FLOW_REQUEST_NONE;
            func_ov03_02249B80();
        } else if (data_02253B8C->request == OV03_FLOW_REQUEST_END) {
            data_02253B8C->request = OV03_FLOW_REQUEST_NONE;
            data_02253B8C->state = OV03_FLOW_ENDED;
        }
        break;
    case OV03_FLOW_START_WIRELESS:
        func_ov03_0224960C();
        break;
    case OV03_FLOW_INIT_PARENT:
        func_ov03_022495E8();
        data_02253B8C->state = OV03_FLOW_ENTRY;
        break;
    case OV03_FLOW_ENTRY:
        data_02253B8C->entryFrames++;
        func_ov03_022493FC();
        break;
    case OV03_FLOW_CHILD_ENTERED:
    case OV03_FLOW_SENDING:
        func_ov03_022493FC();
        break;
    case OV03_FLOW_START_CONNECT:
        func_ov03_022493C8();
        break;
    case OV03_FLOW_CONNECT:
    case OV03_FLOW_CONNECT_PEER:
    case OV03_FLOW_CONNECT_ASKED:
        func_ov03_022491DC();
        break;
    case OV03_FLOW_PEER_DONE:
        func_ov03_022491C4();
        break;
    case OV03_FLOW_END_PARENT:
        data_02253B8C->timer = 0;
        data_02253B8C->state = OV03_FLOW_WAIT_END_PARENT;
        break;
    case OV03_FLOW_WAIT_END_PARENT:
        if (data_02253B8C->timer++ > TIMEOUT) {
            func_ov03_02249188();
        }
        break;
    case OV03_FLOW_SENT:
        sub_020165b4();
        data_02253B8C->timer = 0;
        data_02253B8C->state = OV03_FLOW_WAIT_END_PEER;
        break;
    case OV03_FLOW_WAIT_END_WIRELESS:
        if (data_02253B8C->timer++ > TIMEOUT && func_ov03_02248454() == OV03_WH_IDLE) {
            func_ov03_02247AA0();
            data_02253B8C->state = OV03_FLOW_ENDED_WIRELESS;
        }
        break;
    case OV03_FLOW_PEER_END:
        func_ov03_02247AFC();
        data_02253B8C->timer = 0;
        data_02253B8C->state = OV03_FLOW_WAIT_END_PEER;
        break;
    case OV03_FLOW_WAIT_END_PEER:
        if (data_02253B8C->timer++ > TIMEOUT && func_ov03_02248454() == OV03_WH_IDLE) {
            func_ov03_02247AA0();
            data_02253B8C->state = OV03_FLOW_ENDED_PEER;
        }
        break;
    case OV03_FLOW_PEER_CANCEL:
        func_ov03_02247AFC();
        data_02253B8C->timer = 0;
        data_02253B8C->state = OV03_FLOW_WAIT_END_CANCEL;
        break;
    case OV03_FLOW_WAIT_END_CANCEL:
        if (data_02253B8C->timer++ > TIMEOUT && func_ov03_02248454() == OV03_WH_IDLE) {
            func_ov03_02247AA0();
            data_02253B8C->state = OV03_FLOW_ENDED_CANCEL;
        }
        break;
    case OV03_FLOW_ERROR:
        func_ov03_02247AFC();
        data_02253B8C->timer = 0;
        data_02253B8C->state = OV03_FLOW_WAIT_END_ERROR;
        break;
    case OV03_FLOW_WAIT_END_ERROR:
        if (data_02253B8C->timer++ > TIMEOUT) {
            if (func_ov03_02248454() == OV03_WH_IDLE) {
                func_ov03_02247AA0();
                data_02253B8C->state = OV03_FLOW_ENDED_ERROR;
            } else if (data_02253B8C->timer % TIMEOUT == 1 && data_02253B8C->timer > 55) {
                func_ov03_02247AFC();
            }
        }
        break;
    case OV03_FLOW_END_CONNECT:
        func_ov03_02247AFC();
        data_02253B8C->timer = 0;
        data_02253B8C->state = OV03_FLOW_WAIT_END_CONNECT;
        break;
    case OV03_FLOW_WAIT_END_CONNECT:
        if (data_02253B8C->timer++ > TIMEOUT && func_ov03_02248454() == OV03_WH_IDLE) {
            func_ov03_02247AA0();
            data_02253B8C->state = OV03_FLOW_ENDED;
        }
        break;
    case OV03_FLOW_DISCONNECT:
        func_ov03_02247AFC();
        break;
    case OV03_FLOW_ENDED:
        break;
    }
}

/* 0x022496DC DWCi_MOVGetStatus */
void func_ov03_022496DC(u8 *state, u8 *changed)
{
    *state = data_02253B8C->state;
    if (data_02253B8C->state != data_02253B8C->lastState) {
        *changed = 1;
    } else {
        *changed = 0;
    }
    data_02253B8C->lastState = data_02253B8C->state;
}

/* 0x022496CC DWCi_GetChildInfo */
const Ov03MbUser *func_ov03_022496CC(void)
{
    return sub_02014968(1);
}

/* 0x0224960C _DWCi_MOVSearchChannel */
void func_ov03_0224960C(void)
{
    switch (func_ov03_02248454()) {
    case OV03_WH_IDLE:
        func_ov03_0224837C();
        break;
    case OV03_WH_MEASURECHANNEL:
        data_02253B8C->channel = func_ov03_0224814C();
        data_02253B8C->entryFrames = 0;
        data_02253B8C->state = OV03_FLOW_INIT_PARENT;
        break;
    case OV03_WH_STOP:
        data_02253B8C->entryFrames = 0;
        data_02253B8C->state = OV03_FLOW_INIT_PARENT;
        break;
    case OV03_WH_ERROR:
        func_ov03_02247C4C();
        break;
    case OV03_WH_BUSY:
        break;
    default:
        sub_02006fdc();
        break;
    }
}

/* 0x022495E8 _DWCi_MOVStartWaitChild */
void func_ov03_022495E8(void)
{
    func_ov03_02247938(data_02253B8C->registry.ggid, data_02253B8C->tgid);
}

/* 0x022493FC _DWCi_MOV_WaitandDownloadandBoot_Child (public code, no C of ours) */
void func_ov03_022493FC(void)
{
    switch (func_ov03_02246FB4()) {
    case OV03_MBP_IDLE:
        func_ov03_022478E0(&data_02253B8C->registry, data_02253B8C->channel);
        break;
    case OV03_MBP_ENTRY:
        if (func_ov03_02246F58(OV03_MBP_BMP_ENTRY)) {
            data_02253B8C->state = OV03_FLOW_CHILD_ENTERED;
        } else if (func_ov03_02246F58(OV03_MBP_BMP_DOWNLOAD) || func_ov03_02246F58(OV03_MBP_BMP_BOOTABLE)) {
            data_02253B8C->state = OV03_FLOW_SENDING;
        } else if (data_02253B8C->state == OV03_FLOW_CHILD_ENTERED && !func_ov03_02246F58(OV03_MBP_BMP_ENTRY)) {
            data_02253B8C->state = OV03_FLOW_CHILD_LEFT;
        }
        break;
    case OV03_MBP_SENDING:
        if (func_ov03_02247440()) {
            func_ov03_02247338();
        } else if ((data_02253B8C->state == OV03_FLOW_SENDING || data_02253B8C->state == OV03_FLOW_START_CONNECT) &&
                   !func_ov03_02246F58(OV03_MBP_BMP_DOWNLOAD)) {
            data_02253B8C->state = OV03_FLOW_SENT;
        }
        break;
    case OV03_MBP_COMPLETE:
        data_02253B8C->state = OV03_FLOW_START_CONNECT;
        break;
    case OV03_MBP_ERROR:
        func_ov03_0224731C();
        data_02253B8C->state = OV03_FLOW_READY;
        break;
    case OV03_MBP_STOP:
        switch (func_ov03_02248454()) {
        case OV03_WH_IDLE:
            func_ov03_02247AA0();
            break;
        case OV03_WH_STOP:
            data_02253B8C->state = OV03_FLOW_FAILED;
            break;
        case OV03_WH_BUSY:
            break;
        default:
            data_02253B8C->state = OV03_FLOW_FAILED;
            break;
        }
        break;
    }
}

/* 0x022493C8 _DWCi_MOV_ReadyMovUserID */
void func_ov03_022493C8(void)
{
    func_ov03_02249100();
    func_ov03_02247D50(func_ov03_0224914C);
    data_02253B8C->state = OV03_FLOW_CONNECT;
}

/* 0x022491DC _DWCi_MOV_MovUserID (public code, no C of ours): goes on by the code that the other console sends */
void func_ov03_022491DC(void)
{
    switch (func_ov03_02248454()) {
    case OV03_WH_IDLE:
        func_ov03_02247D64(OV03_WH_DS_PARENT, data_02253B8C->tgid + 1, data_02253B8C->channel);
        break;
    case OV03_WH_CONNECTED:
    case OV03_WH_DATASHARING:
    case OV03_WH_KEYSHARING:
        func_ov03_02248FA4(0, data_02253B8C->step, (u8 *)data_02253B8C->settings + data_02253B8C->step % 16 * 0x40);
        func_ov03_02248EB4();
        if (data_02253B8C->state == OV03_FLOW_ERROR) {
            break;
        }
        if (data_02253B8C->silence > 480) {
            data_02253B8C->state = OV03_FLOW_ERROR;
            break;
        }
        if (func_ov03_02248E9C() == 0x10 || func_ov03_02248E9C() == 0x20) {
            func_ov03_02248E9C(); /* the original reads it once more and does not use it */
            data_02253B8C->state = OV03_FLOW_CONNECT_ASKED;
        } else if (func_ov03_02248E9C() == 0x40) {
            data_02253B8C->state = OV03_FLOW_PEER_DONE;
        } else if (func_ov03_02248E9C() == 0xff) {
            data_02253B8C->state = OV03_FLOW_ERROR;
        } else if (func_ov03_02248E9C() == 0x50) {
            data_02253B8C->state = OV03_FLOW_PEER_END;
        } else if (func_ov03_02248E9C() == 0x60) {
            data_02253B8C->state = OV03_FLOW_PEER_CANCEL;
        } else if (func_ov03_02248E9C() == 0x70) {
            data_02253B8C->state = OV03_FLOW_ERROR;
        } else if (func_ov03_02248E9C() == 0) {
            data_02253B8C->state = OV03_FLOW_CONNECT;
        } else if (func_ov03_02248E9C() == 0xbd) {
            data_02253B8C->state = OV03_FLOW_CONNECT_PEER;
        } else {
            data_02253B8C->state = OV03_FLOW_FAILED;
        }
        break;
    }
}

/* 0x022491C4 _DWCi_MOV_EraseFlashData */
void func_ov03_022491C4(void)
{
    data_02253B8C->state = OV03_FLOW_DONE;
}

/* 0x02249188 _DWCi_MOVEnd */
BOOL func_ov03_02249188(void)
{
    if (func_ov03_02248454() == OV03_WH_IDLE) {
        func_ov03_02247AA0();
        data_02253B8C->state = OV03_FLOW_READY;
        return 1;
    }
    return 0;
}

/* 0x0224914C JudgeConnectableChild: only the console that got the program */
BOOL func_ov03_0224914C(Ov03StartParentCallback *cb)
{
    u16 playerNo = func_ov03_02246D98(cb->mac);

    if (playerNo == 0) {
        return 0;
    }
    data_02253B8C->children[playerNo - 1] = func_ov03_02246E58(playerNo);
    return 1;
}

/* 0x02249100 Parent_InitDataShare */
void func_ov03_02249100(void)
{
    sub_02007528(data_02253B8C->received.raw, 0, FRAME_AREA);
    sub_02007528(&data_02253B8C->sendFrame, 0, FRAME_AREA);
    data_02253B8C->sendFramep = &data_02253B8C->sendFrame;
}

/* 0x02248FA4 Parent_StepDataShare */
void func_ov03_02248FA4(u16 code, u16 step, const void *data)
{
    u16 i;

    if (data_02253B8C->answered == 1) {
        data_02253B8C->sendFramep->code = code;
        data_02253B8C->sendFramep->step = step;
        sub_020075bc(data, data_02253B8C->sendFramep->data, sizeof(data_02253B8C->sendFramep->data));
    } else {
        data_02253B8C->silence++;
        data_02253B8C->sendFramep->code = 0xbc;
        data_02253B8C->sendFramep->data[0] = data_02253B8C->language;
    }
    if (func_ov03_02248454() != OV03_WH_DATASHARING) {
        return;
    }
    if (!func_ov03_02247C74(&data_02253B8C->sendFrame)) {
        data_02253B8C->silence += 4;
        return;
    }
    if (data_02253B8C->answered == 0) {
        data_02253B8C->silence++;
    } else {
        data_02253B8C->silence = 0;
        if (func_ov03_02248468() != 3) {
            data_02253B8C->state = OV03_FLOW_ERROR;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        u16 *shared = func_ov03_02247D24(i);

        if (shared != 0) {
            sub_020075bc(shared, &data_02253B8C->received.frames[i], sizeof(Ov03MoveFrame));
            data_02253B8C->hasFrame[i] = 1;
        } else {
            data_02253B8C->hasFrame[i] = 0;
        }
    }
}

/* 0x02248EB4 Parent_data_receive_progress: only console 1 is looked at */
void func_ov03_02248EB4(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        if (data_02253B8C->hasFrame[i] != 0) {
            /* over the bytes: the ROM works out the start of the area first, then the frame in it (0x02248EEC) */
            Ov03MoveFrame *frame = (Ov03MoveFrame *)&data_02253B8C->received.raw[i * sizeof(Ov03MoveFrame)];

            if (i == 1) {
                if (data_02253B8C->answered == 1) {
                    if (frame->code != 0x10) {
                        return;
                    }
                    data_02253B8C->goOnCount++;
                    if (!(data_02253B8C->goOnCount & 1)) {
                        data_02253B8C->step++;
                        if (data_02253B8C->step >= STEPS) {
                            data_02253B8C->step = 0;
                        }
                    }
                } else {
                    data_02253B8C->childCode = 0xbc;
                    if (frame->code == 0xbd) {
                        data_02253B8C->answered = 1;
                        data_02253B8C->step = 0;
                        data_02253B8C->goOnCount = 0;
                    }
                }
            }
        }
    }
}

/* 0x02248E9C Parent_get_child_data_kind */
u16 func_ov03_02248E9C(void)
{
    return data_02253B8C->received.frames[1].code;
}
