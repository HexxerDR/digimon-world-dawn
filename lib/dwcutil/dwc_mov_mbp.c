/* ov03_02246d98: the parent of a DS Download Play session, with which the Wi-Fi setup moves its settings to another console
 * (dwc_mov_mbp.c of Nintendo's DWC utility). Bitmaps hold in which state each child is, by its number (AID). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_h.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

/* what 02246E8C tells of a child */
enum { CHILD_NONE, CHILD_CONNECTING, CHILD_REQUEST, CHILD_ENTRY, CHILD_DOWNLOADING, CHILD_BOOTABLE, CHILD_REBOOT };

Ov03MbpWork *data_02253B68;
u16 *data_02253B6C[6]; /* the bitmaps, filled at every call of 02246F58 */

u16 func_ov03_02246FB4(void);
s32 func_ov03_02246E8C(u16 child);
void func_ov03_02246FC8(u16 state);
void func_ov03_02246FDC(u16 child, u32 status, void *arg);
void func_ov03_02247598(u16 child);
void func_ov03_0224767C(u16 child);
void func_ov03_02247760(u16 child);
BOOL func_ov03_0224780C(const Ov03MbRegistry *game);

/* takes a child out of all bitmaps */
static inline void DisconnectChildFromBmp(u16 child)
{
    u16 mask = ~(1 << child);
    s32 enabled = sub_02006b84();

    data_02253B68->state.connect &= mask;
    data_02253B68->state.request &= mask;
    data_02253B68->state.entry &= mask;
    data_02253B68->state.download &= mask;
    data_02253B68->state.bootable &= mask;
    data_02253B68->state.reboot &= mask;
    sub_02006b98(enabled);
}

static inline void DisconnectChild(u16 child)
{
    DisconnectChildFromBmp(child);
    sub_02016408(child);
}

/* MBPi_CheckAllReboot: when every child has started the program, the library ends */
static inline void CheckAllReboot(void)
{
    if (data_02253B68->state.connect == data_02253B68->state.reboot) {
        sub_020165b4();
    }
}

/* 0x02247A54 DWCi_MOV_MBP_MemInit */
void func_ov03_02247A54(Ov03MbpWork *work)
{
    data_02253B68 = work;
    func_ov03_02248E60(&work->whWork);
    data_02253B68->mbWorkp = 0;
    data_02253B68->fileBufp = 0;
}

/* 0x02247938 DWCi_MOV_MBP_Init */
void func_ov03_02247938(u32 ggid, u32 tgid)
{
    Ov03OwnerInfo info;
    Ov03MbUser user;

    sub_02006d84(&info);
    user.favoriteColor = info.favoriteColor;
    user.nameLength = info.nickNameLength;
    sub_020075bc(info.nickName, user.name, info.nickNameLength * 2);
    user.playerNo = 0;
    {
        Ov03MbpState state = { 0 };
        data_02253B68->state = state;
    }
    data_02253B68->mbWorkp = data_02253B68->mbWork;
    if (sub_02016b10(data_02253B68->mbWorkp, &user, ggid, tgid, 2) != 0) {
        sub_02006fdc();
    }
    sub_020169fc(0x100, OV03_MBP_CHILDREN);
    sub_02014a04(func_ov03_02246FDC);
    func_ov03_02246FC8(OV03_MBP_IDLE);
}

/* 0x022478E0 DWCi_MOV_MBP_Start */
void func_ov03_022478E0(const Ov03MbRegistry *game, u16 channel)
{
    func_ov03_02246FC8(OV03_MBP_ENTRY);
    if (sub_020166c4(channel) != 0) {
        func_ov03_02246FC8(OV03_MBP_ERROR);
        return;
    }
    if (func_ov03_0224780C(game) != 0) {
        return;
    }
    sub_02006fdc();
}

/* 0x0224780C DWCi_MOV_MBP_RegistFile */
BOOL func_ov03_0224780C(const Ov03MbRegistry *game)
{
    u8 file[0x48]; /* FSFile */
    u8 *p;
    BOOL done = 0;

    if (game->romFilePath == 0) {
        p = 0;
    } else {
        sub_0200ae30(file);
        if (sub_0200aae0(file, game->romFilePath) == 0) {
            return 0;
        }
        p = file;
    }
    if (sub_020157b8(p) != 0) {
        data_02253B68->fileBufp = data_02253B68->fileBuf;
        if (data_02253B68->fileBufp != 0) {
            if (sub_0201534c(p, data_02253B68->fileBufp, sizeof(data_02253B68->fileBuf)) != 0) {
                if (sub_02014fe0(game, data_02253B68->fileBufp) != 0) {
                    done = 1;
                }
            }
        }
    }
    if (p == file) {
        sub_0200aa98(file);
    }
    return done;
}

/* 0x02247760 DWCi_MOV_MBP_AcceptChild */
void func_ov03_02247760(u16 child)
{
    if (sub_02014810(child, 1) == 0) {
        DisconnectChild(child);
    }
}

/* 0x0224767C DWCi_MOV_MBP_KickChild */
void func_ov03_0224767C(u16 child)
{
    if (sub_02014810(child, 0) == 0) {
        DisconnectChild(child);
        return;
    }
    {
        s32 enabled = sub_02006b84();

        data_02253B68->state.request &= ~(1 << child);
        data_02253B68->state.connect &= ~(1 << child);
        sub_02006b98(enabled);
    }
}

/* 0x02247598 DWCi_MOV_MBP_StartDownload */
void func_ov03_02247598(u16 child)
{
    if (sub_02014810(child, 2) == 0) {
        DisconnectChild(child);
        return;
    }
    {
        s32 enabled = sub_02006b84();

        data_02253B68->state.entry &= ~(1 << child);
        data_02253B68->state.download |= 1 << child;
        sub_02006b98(enabled);
    }
}

/* 0x022474AC DWCi_MOV_MBP_StartDownloadAll: a child that is connected and has not asked for the program is dropped */
void func_ov03_022474AC(void)
{
    u16 child;

    func_ov03_02246FC8(OV03_MBP_SENDING);
    for (child = 1; child < 16; child++) {
        if ((data_02253B68->state.connect & (1 << child)) == 0) {
            continue;
        }
        if (data_02253B68->state.request & (1 << child)) {
            continue;
        }
        if ((data_02253B68->state.entry & (1 << child)) == 0) {
            DisconnectChild(child);
            continue;
        }
        func_ov03_02247598(child);
    }
}

/* 0x02247440 DWCi_MOV_MBP_IsBootableAll */
BOOL func_ov03_02247440(void)
{
    u16 child;

    if (data_02253B68->state.connect == 0) {
        return 0;
    }
    for (child = 1; child < 16; child++) {
        if (data_02253B68->state.connect & (1 << child)) {
            if (sub_0201490c(child) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

/* 0x02247338 DWCi_MOV_MBP_StartRebootAll (public code, no C of ours) */
void func_ov03_02247338(void)
{
    u16 child;
    u16 sent = 0;

    for (child = 1; child < 16; child++) {
        if ((data_02253B68->state.bootable & (1 << child)) == 0) {
            continue;
        }
        if (sub_02014810(child, 3) == 0) {
            DisconnectChild(child);
            continue;
        }
        sent |= 1 << child;
    }
    if (sent == 0) {
        func_ov03_02246FC8(OV03_MBP_ERROR);
        return;
    }
    func_ov03_02246FC8(OV03_MBP_REBOOTING);
}

/* 0x0224731C DWCi_MOV_MBP_Cancel */
void func_ov03_0224731C(void)
{
    func_ov03_02246FC8(OV03_MBP_CANCEL);
    sub_020165b4();
}

/* 0x02246FDC ParentStateCallback: the library calls it (status: MB_COMM_PSTATE_...) */
void func_ov03_02246FDC(u16 child, u32 status, void *arg)
{
    switch (status) {
    case 1: /* INIT_COMPLETE */
        break;
    case 2: { /* CONNECTED */
        Ov03StartParentCallback *p = arg;

        if (func_ov03_02246FB4() != OV03_MBP_ENTRY) {
            break;
        }
        {
            u16 *bmp = &data_02253B68->state.connect;
            s32 enabled = sub_02006b84();

            *bmp |= 1 << child;
            sub_02006b98(enabled);
        }
        {
            u8 *mac = data_02253B68->children[child - 1].mac;

            mac[0] = p->mac[0];
            mac[1] = p->mac[1];
            mac[2] = p->mac[2];
            mac[3] = p->mac[3];
            mac[4] = p->mac[4];
            mac[5] = p->mac[5];
        }
        data_02253B68->children[child - 1].playerNo = child;
        break;
    }
    case 3: /* DISCONNECTED */
        if (func_ov03_02246E8C(child) != CHILD_REBOOT) {
            DisconnectChildFromBmp(child);
        }
        break;
    case 4: /* KICKED */
        break;
    case 10: { /* REQUESTED */
        const Ov03MbUser *user;

        if (func_ov03_02246FB4() != OV03_MBP_ENTRY) {
            func_ov03_0224767C(child);
            break;
        }
        data_02253B68->state.request |= 1 << child;
        func_ov03_02247760(child);
        user = sub_02014968(child);
        if (user != 0) {
            sub_020075bc(user, &data_02253B68->children[child - 1].user, sizeof(Ov03MbUser));
        }
        break;
    }
    case 5: /* REQ_ACCEPTED */
        break;
    case 14: /* WAIT_TO_SEND */
        data_02253B68->state.request &= ~(1 << child);
        data_02253B68->state.entry |= 1 << child;
        if (func_ov03_02246FB4() == OV03_MBP_SENDING) {
            func_ov03_02247598(child);
        }
        break;
    case 6: /* SEND_PROCEED */
        break;
    case 7: /* SEND_COMPLETE */
        data_02253B68->state.download &= ~(1 << child);
        data_02253B68->state.bootable |= 1 << child;
        break;
    case 8: /* BOOT_REQUEST */
        break;
    case 9: /* BOOT_STARTABLE */
        data_02253B68->state.bootable &= ~(1 << child);
        data_02253B68->state.reboot |= 1 << child;
        CheckAllReboot();
        break;
    case 11: /* MEMBER_FULL */
        break;
    case 12: /* END */
        if (func_ov03_02246FB4() == OV03_MBP_REBOOTING) {
            func_ov03_02246FC8(OV03_MBP_COMPLETE);
        } else {
            func_ov03_02246FC8(OV03_MBP_STOP);
        }
        if (data_02253B68->fileBufp != 0) {
            data_02253B68->fileBufp = 0;
        }
        if (data_02253B68->mbWorkp != 0) {
            data_02253B68->mbWorkp = 0;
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
            func_ov03_02246FC8(OV03_MBP_ERROR);
            break;
        }
        break;
    }
    default:
        sub_02006fdc();
    }
}

/* 0x02246FC8 DWCi_MOV_MBP_ChangeState */
void func_ov03_02246FC8(u16 state)
{
    data_02253B68->state.state = state;
}

/* 0x02246FB4 DWCi_MOV_MBP_GetState */
u16 func_ov03_02246FB4(void)
{
    return data_02253B68->state.state;
}

/* 0x02246F58 DWCi_MOV_MBP_GetChildBmp */
u16 func_ov03_02246F58(s32 kind)
{
    data_02253B6C[OV03_MBP_BMP_CONNECT] = &data_02253B68->state.connect;
    data_02253B6C[OV03_MBP_BMP_REQUEST] = &data_02253B68->state.request;
    data_02253B6C[OV03_MBP_BMP_ENTRY] = &data_02253B68->state.entry;
    data_02253B6C[OV03_MBP_BMP_DOWNLOAD] = &data_02253B68->state.download;
    data_02253B6C[OV03_MBP_BMP_BOOTABLE] = &data_02253B68->state.bootable;
    data_02253B6C[OV03_MBP_BMP_REBOOT] = &data_02253B68->state.reboot;
    return *data_02253B6C[kind];
}

/* 0x02246E8C DWCi_MOV_MBP_GetChildState */
s32 func_ov03_02246E8C(u16 child)
{
    Ov03MbpState state;
    u16 mask = 1 << child;
    s32 enabled = sub_02006b84();

    if ((data_02253B68->state.connect & mask) == 0) {
        sub_02006b98(enabled);
        return CHILD_NONE;
    }
    sub_020075bc(&data_02253B68->state, &state, sizeof(Ov03MbpState));
    sub_02006b98(enabled);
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
Ov03MbpChild *func_ov03_02246E58(u16 child)
{
    if (data_02253B68->state.connect & (1 << child)) {
        return &data_02253B68->children[child - 1];
    }
    return 0;
}

/* 0x02246D98 DWCi_MOV_MBP_GetPlayerNo */
u16 func_ov03_02246D98(const u8 *mac)
{
    u16 child;

    for (child = 1; child < OV03_MBP_CHILDREN + 1; child++) {
        const u8 *childMac;

        if ((data_02253B68->state.connect & (1 << child)) == 0) {
            continue;
        }
        childMac = data_02253B68->children[child - 1].mac;
        if (mac[0] == childMac[0] && mac[1] == childMac[1] && mac[2] == childMac[2] && mac[3] == childMac[3] &&
            mac[4] == childMac[4] && mac[5] == childMac[5]) {
            return data_02253B68->children[child - 1].playerNo;
        }
    }
    return 0;
}
