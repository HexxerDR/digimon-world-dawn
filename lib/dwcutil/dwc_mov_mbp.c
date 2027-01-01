/* dwc_mov_mbp.c (ov03, 0x02246D98): the parent of a DS Download Play session, with which the Wi-Fi setup moves its settings to another console
 * (dwc_mov_mbp.c of Nintendo's DWC utility). Bitmaps hold in which state each child is, by its number (AID). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

/* what 02246E8C tells of a child */
enum { CHILD_NONE, CHILD_CONNECTING, CHILD_REQUEST, CHILD_ENTRY, CHILD_DOWNLOADING, CHILD_BOOTABLE, CHILD_REBOOT };

/* 0x02253B68 */
Ov03MbpWork *dwc_mov_mbp_wb;
/* 0x02253B6C */
u16 *BITMAP_TABLE[6]; /* the bitmaps, filled at every call of 02246F58 */

u16 DWCi_MOV_MBP_GetState(void);
s32 DWCi_MOV_MBP_GetChildState(u16 child);
void DWCi_MOV_MBP_ChangeState(u16 state);
void ParentStateCallback(u16 child, u32 status, void *arg);
void DWCi_MOV_MBP_StartDownload(u16 child);
void DWCi_MOV_MBP_KickChild(u16 child);
void DWCi_MOV_MBP_AcceptChild(u16 child);
BOOL DWCi_MOV_MBP_RegistFile(const Ov03MbRegistry *game);

/* takes a child out of all bitmaps */
static inline void DisconnectChildFromBmp(u16 child)
{
    u16 mask = ~(1 << child);
    s32 enabled = OS_DisableInterrupts();

    dwc_mov_mbp_wb->state.connect &= mask;
    dwc_mov_mbp_wb->state.request &= mask;
    dwc_mov_mbp_wb->state.entry &= mask;
    dwc_mov_mbp_wb->state.download &= mask;
    dwc_mov_mbp_wb->state.bootable &= mask;
    dwc_mov_mbp_wb->state.reboot &= mask;
    OS_RestoreInterrupts(enabled);
}

static inline void DisconnectChild(u16 child)
{
    DisconnectChildFromBmp(child);
    MB_DisconnectChild(child);
}

/* MBPi_CheckAllReboot: when every child has started the program, the library ends */
static inline void CheckAllReboot(void)
{
    if (dwc_mov_mbp_wb->state.connect == dwc_mov_mbp_wb->state.reboot) {
        MB_EndToIdle();
    }
}

/* 0x02247A54 DWCi_MOV_MBP_MemInit */
void DWCi_MOV_MBP_MemInit(Ov03MbpWork *work)
{
    dwc_mov_mbp_wb = work;
    DWCi_MOV_WH_MemInit(&work->whWork);
    dwc_mov_mbp_wb->mbWorkp = 0;
    dwc_mov_mbp_wb->fileBufp = 0;
}

/* 0x02247938 DWCi_MOV_MBP_Init */
void DWCi_MOV_MBP_Init(u32 ggid, u32 tgid)
{
    Ov03OwnerInfo info;
    Ov03MbUser user;

    OS_GetOwnerInfo(&info);
    user.favoriteColor = info.favoriteColor;
    user.nameLength = info.nickNameLength;
    MI_CpuCopy8(info.nickName, user.name, info.nickNameLength * 2);
    user.playerNo = 0;
    {
        Ov03MbpState state = { 0 };
        dwc_mov_mbp_wb->state = state;
    }
    dwc_mov_mbp_wb->mbWorkp = dwc_mov_mbp_wb->mbWork;
    if (MB_Init(dwc_mov_mbp_wb->mbWorkp, &user, ggid, tgid, 2) != 0) {
        OS_Terminate();
    }
    MB_SetParentCommParam(0x100, OV03_MBP_CHILDREN);
    MB_CommSetParentStateCallback(ParentStateCallback);
    DWCi_MOV_MBP_ChangeState(OV03_MBP_IDLE);
}

/* 0x022478E0 DWCi_MOV_MBP_Start */
void DWCi_MOV_MBP_Start(const Ov03MbRegistry *game, u16 channel)
{
    DWCi_MOV_MBP_ChangeState(OV03_MBP_ENTRY);
    if (MB_StartParentFromIdle(channel) != 0) {
        DWCi_MOV_MBP_ChangeState(OV03_MBP_ERROR);
        return;
    }
    if (DWCi_MOV_MBP_RegistFile(game) != 0) {
        return;
    }
    OS_Terminate();
}

/* 0x0224780C DWCi_MOV_MBP_RegistFile */
BOOL DWCi_MOV_MBP_RegistFile(const Ov03MbRegistry *game)
{
    u8 file[0x48]; /* FSFile */
    u8 *p;
    BOOL done = 0;

    if (game->romFilePath == 0) {
        p = 0;
    } else {
        FS_InitFile(file);
        if (FS_OpenFile(file, game->romFilePath) == 0) {
            return 0;
        }
        p = file;
    }
    if (MB_GetSegmentLength(p) != 0) {
        dwc_mov_mbp_wb->fileBufp = dwc_mov_mbp_wb->fileBuf;
        if (dwc_mov_mbp_wb->fileBufp != 0) {
            if (MB_ReadSegment(p, dwc_mov_mbp_wb->fileBufp, sizeof(dwc_mov_mbp_wb->fileBuf)) != 0) {
                if (MB_RegisterFile(game, dwc_mov_mbp_wb->fileBufp) != 0) {
                    done = 1;
                }
            }
        }
    }
    if (p == file) {
        FS_CloseFile(file);
    }
    return done;
}

/* 0x02247760 DWCi_MOV_MBP_AcceptChild */
void DWCi_MOV_MBP_AcceptChild(u16 child)
{
    if (MB_CommResponseRequest(child, 1) == 0) {
        DisconnectChild(child);
    }
}

/* 0x0224767C DWCi_MOV_MBP_KickChild */
void DWCi_MOV_MBP_KickChild(u16 child)
{
    if (MB_CommResponseRequest(child, 0) == 0) {
        DisconnectChild(child);
        return;
    }
    {
        s32 enabled = OS_DisableInterrupts();

        dwc_mov_mbp_wb->state.request &= ~(1 << child);
        dwc_mov_mbp_wb->state.connect &= ~(1 << child);
        OS_RestoreInterrupts(enabled);
    }
}

/* 0x02247598 DWCi_MOV_MBP_StartDownload */
void DWCi_MOV_MBP_StartDownload(u16 child)
{
    if (MB_CommResponseRequest(child, 2) == 0) {
        DisconnectChild(child);
        return;
    }
    {
        s32 enabled = OS_DisableInterrupts();

        dwc_mov_mbp_wb->state.entry &= ~(1 << child);
        dwc_mov_mbp_wb->state.download |= 1 << child;
        OS_RestoreInterrupts(enabled);
    }
}

/* 0x022474AC DWCi_MOV_MBP_StartDownloadAll: a child that is connected and has not asked for the program is dropped */
void DWCi_MOV_MBP_StartDownloadAll(void)
{
    u16 child;

    DWCi_MOV_MBP_ChangeState(OV03_MBP_SENDING);
    for (child = 1; child < 16; child++) {
        if ((dwc_mov_mbp_wb->state.connect & (1 << child)) == 0) {
            continue;
        }
        if (dwc_mov_mbp_wb->state.request & (1 << child)) {
            continue;
        }
        if ((dwc_mov_mbp_wb->state.entry & (1 << child)) == 0) {
            DisconnectChild(child);
            continue;
        }
        DWCi_MOV_MBP_StartDownload(child);
    }
}

/* 0x02247440 DWCi_MOV_MBP_IsBootableAll */
BOOL DWCi_MOV_MBP_IsBootableAll(void)
{
    u16 child;

    if (dwc_mov_mbp_wb->state.connect == 0) {
        return 0;
    }
    for (child = 1; child < 16; child++) {
        if (dwc_mov_mbp_wb->state.connect & (1 << child)) {
            if (MB_CommIsBootable(child) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

/* 0x02247338 DWCi_MOV_MBP_StartRebootAll (public code, no C of ours) */
void DWCi_MOV_MBP_StartRebootAll(void)
{
    u16 child;
    u16 sent = 0;

    for (child = 1; child < 16; child++) {
        if ((dwc_mov_mbp_wb->state.bootable & (1 << child)) == 0) {
            continue;
        }
        if (MB_CommResponseRequest(child, 3) == 0) {
            DisconnectChild(child);
            continue;
        }
        sent |= 1 << child;
    }
    if (sent == 0) {
        DWCi_MOV_MBP_ChangeState(OV03_MBP_ERROR);
        return;
    }
    DWCi_MOV_MBP_ChangeState(OV03_MBP_REBOOTING);
}

/* 0x0224731C DWCi_MOV_MBP_Cancel */
void DWCi_MOV_MBP_Cancel(void)
{
    DWCi_MOV_MBP_ChangeState(OV03_MBP_CANCEL);
    MB_EndToIdle();
}

/* 0x02246FDC ParentStateCallback: the library calls it (status: MB_COMM_PSTATE_...) */
void ParentStateCallback(u16 child, u32 status, void *arg)
{
    switch (status) {
    case 1: /* INIT_COMPLETE */
        break;
    case 2: { /* CONNECTED */
        Ov03StartParentCallback *p = arg;

        if (DWCi_MOV_MBP_GetState() != OV03_MBP_ENTRY) {
            break;
        }
        {
            u16 *bmp = &dwc_mov_mbp_wb->state.connect;
            s32 enabled = OS_DisableInterrupts();

            *bmp |= 1 << child;
            OS_RestoreInterrupts(enabled);
        }
        {
            u8 *mac = dwc_mov_mbp_wb->children[child - 1].mac;

            mac[0] = p->mac[0];
            mac[1] = p->mac[1];
            mac[2] = p->mac[2];
            mac[3] = p->mac[3];
            mac[4] = p->mac[4];
            mac[5] = p->mac[5];
        }
        dwc_mov_mbp_wb->children[child - 1].playerNo = child;
        break;
    }
    case 3: /* DISCONNECTED */
        if (DWCi_MOV_MBP_GetChildState(child) != CHILD_REBOOT) {
            DisconnectChildFromBmp(child);
        }
        break;
    case 4: /* KICKED */
        break;
    case 10: { /* REQUESTED */
        const Ov03MbUser *user;

        if (DWCi_MOV_MBP_GetState() != OV03_MBP_ENTRY) {
            DWCi_MOV_MBP_KickChild(child);
            break;
        }
        dwc_mov_mbp_wb->state.request |= 1 << child;
        DWCi_MOV_MBP_AcceptChild(child);
        user = MB_CommGetChildUser(child);
        if (user != 0) {
            MI_CpuCopy8(user, &dwc_mov_mbp_wb->children[child - 1].user, sizeof(Ov03MbUser));
        }
        break;
    }
    case 5: /* REQ_ACCEPTED */
        break;
    case 14: /* WAIT_TO_SEND */
        dwc_mov_mbp_wb->state.request &= ~(1 << child);
        dwc_mov_mbp_wb->state.entry |= 1 << child;
        if (DWCi_MOV_MBP_GetState() == OV03_MBP_SENDING) {
            DWCi_MOV_MBP_StartDownload(child);
        }
        break;
    case 6: /* SEND_PROCEED */
        break;
    case 7: /* SEND_COMPLETE */
        dwc_mov_mbp_wb->state.download &= ~(1 << child);
        dwc_mov_mbp_wb->state.bootable |= 1 << child;
        break;
    case 8: /* BOOT_REQUEST */
        break;
    case 9: /* BOOT_STARTABLE */
        dwc_mov_mbp_wb->state.bootable &= ~(1 << child);
        dwc_mov_mbp_wb->state.reboot |= 1 << child;
        CheckAllReboot();
        break;
    case 11: /* MEMBER_FULL */
        break;
    case 12: /* END */
        if (DWCi_MOV_MBP_GetState() == OV03_MBP_REBOOTING) {
            DWCi_MOV_MBP_ChangeState(OV03_MBP_COMPLETE);
        } else {
            DWCi_MOV_MBP_ChangeState(OV03_MBP_STOP);
        }
        if (dwc_mov_mbp_wb->fileBufp != 0) {
            dwc_mov_mbp_wb->fileBufp = 0;
        }
        if (dwc_mov_mbp_wb->mbWorkp != 0) {
            dwc_mov_mbp_wb->mbWorkp = 0;
        }
        break;
    case 13: { /* ERROR */
        Ov03MbError *error = arg;

        switch (error->errcode) {
        case 8: /* MB_ERRCODE_WM_FAILURE */
            break;
        case 1:
        case 2:
        case 9:
            DWCi_MOV_MBP_ChangeState(OV03_MBP_ERROR);
            break;
        }
        break;
    }
    default:
        OS_Terminate();
    }
}

/* 0x02246FC8 DWCi_MOV_MBP_ChangeState */
void DWCi_MOV_MBP_ChangeState(u16 state)
{
    dwc_mov_mbp_wb->state.state = state;
}

/* 0x02246FB4 DWCi_MOV_MBP_GetState */
u16 DWCi_MOV_MBP_GetState(void)
{
    return dwc_mov_mbp_wb->state.state;
}

/* 0x02246F58 DWCi_MOV_MBP_GetChildBmp */
u16 DWCi_MOV_MBP_GetChildBmp(s32 kind)
{
    BITMAP_TABLE[OV03_MBP_BMP_CONNECT] = &dwc_mov_mbp_wb->state.connect;
    BITMAP_TABLE[OV03_MBP_BMP_REQUEST] = &dwc_mov_mbp_wb->state.request;
    BITMAP_TABLE[OV03_MBP_BMP_ENTRY] = &dwc_mov_mbp_wb->state.entry;
    BITMAP_TABLE[OV03_MBP_BMP_DOWNLOAD] = &dwc_mov_mbp_wb->state.download;
    BITMAP_TABLE[OV03_MBP_BMP_BOOTABLE] = &dwc_mov_mbp_wb->state.bootable;
    BITMAP_TABLE[OV03_MBP_BMP_REBOOT] = &dwc_mov_mbp_wb->state.reboot;
    return *BITMAP_TABLE[kind];
}

/* 0x02246E8C DWCi_MOV_MBP_GetChildState */
s32 DWCi_MOV_MBP_GetChildState(u16 child)
{
    Ov03MbpState state;
    u16 mask = 1 << child;
    s32 enabled = OS_DisableInterrupts();

    if ((dwc_mov_mbp_wb->state.connect & mask) == 0) {
        OS_RestoreInterrupts(enabled);
        return CHILD_NONE;
    }
    MI_CpuCopy8(&dwc_mov_mbp_wb->state, &state, sizeof(Ov03MbpState));
    OS_RestoreInterrupts(enabled);
    if (state.request & mask) {
        return CHILD_REQUEST;
    }
    if (state.entry & mask) {
        return CHILD_ENTRY;
    }
    if (state.download & mask) {
        return CHILD_DOWNLOADING;
    }
    if (state.bootable & mask) {
        return CHILD_BOOTABLE;
    }
    if (state.reboot & mask) {
        return CHILD_REBOOT;
    }
    return CHILD_CONNECTING;
}

/* 0x02246E58 DWCi_MOV_MBP_GetChildInfo */
Ov03MbpChild *DWCi_MOV_MBP_GetChildInfo(u16 child)
{
    if (dwc_mov_mbp_wb->state.connect & (1 << child)) {
        return &dwc_mov_mbp_wb->children[child - 1];
    }
    return 0;
}

/* 0x02246D98 DWCi_MOV_MBP_GetPlayerNo */
u16 DWCi_MOV_MBP_GetPlayerNo(const u8 *mac)
{
    u16 child;

    for (child = 1; child < OV03_MBP_CHILDREN + 1; child++) {
        const u8 *childMac;

        if ((dwc_mov_mbp_wb->state.connect & (1 << child)) == 0) {
            continue;
        }
        childMac = dwc_mov_mbp_wb->children[child - 1].mac;
        if (mac[0] == childMac[0] && mac[1] == childMac[1] && mac[2] == childMac[2] && mac[3] == childMac[3] &&
            mac[4] == childMac[4] && mac[5] == childMac[5]) {
            return dwc_mov_mbp_wb->children[child - 1].playerNo;
        }
    }
    return 0;
}
