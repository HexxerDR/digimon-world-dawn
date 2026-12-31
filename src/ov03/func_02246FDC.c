#include "types.h"

/* DWC util MB parent: ParentStateCallback (dwc_mov_mbp.c; older version: inline bitmap clear without the
   reboot check on disconnect, MBPi_CheckAllReboot inlined) */
typedef struct {
    u8 user[0x16];
    u8 macAddress[6];
    u16 playerNo;
} ChildInfo;

typedef struct {
    u16 h0;
    u16 connectChildBmp;
    u16 requestChildBmp;
    u16 entryChildBmp;
    u16 downloadChildBmp;
    u16 bootableChildBmp;
    u16 rebootChildBmp;
} MbpState;

typedef struct {
    MbpState state;
    ChildInfo childInfo[15];
    u8 pad[0x1b140 - 0xe - 15 * 0x1e];
    void *mbWorkp;
    void *fileBufp;
} MbpWork;

typedef struct {
    u8 pad0[0xa];
    u8 macAddress[6];
} WMStartParentCallback;

typedef struct {
    u16 errcode;
} MBErrorStatus;

extern MbpWork *data_02253B68;

s32 func_ov03_02246FB4(void);
s32 func_ov03_02246E8C(u16);
void func_ov03_02246FC8(s32);
void func_ov03_0224767C(u16);
void func_ov03_02247760(u16);
void func_ov03_02247598(u16);
u32 sub_02006b84(void);
void sub_02006b98(u32);
const void *sub_02014968(u16);
void sub_020075bc(const void *, void *, u32);
void sub_020165b4(void);
void sub_02006fdc(void);

static inline void MovMbp_DisconnectChildFromBmp(u16 aid)
{
    u16 mask = ~(1 << aid);
    u32 enabled = sub_02006b84();

    data_02253B68->state.connectChildBmp &= mask;
    data_02253B68->state.requestChildBmp &= mask;
    data_02253B68->state.entryChildBmp &= mask;
    data_02253B68->state.downloadChildBmp &= mask;
    data_02253B68->state.bootableChildBmp &= mask;
    data_02253B68->state.rebootChildBmp &= mask;
    sub_02006b98(enabled);
}

static inline void MBPi_CheckAllReboot(void)
{
    if (data_02253B68->state.connectChildBmp == data_02253B68->state.rebootChildBmp) {
        sub_020165b4();
    }
}

void func_ov03_02246FDC(u16 childAid, u32 status, void *arg)
{
    switch (status) {
    case 1:
        break;
    case 2: {
        WMStartParentCallback *p = arg;

        if (func_ov03_02246FB4() != 2) {
            break;
        }
        {
            u16 *bmp = &data_02253B68->state.connectChildBmp;
            u32 enabled = sub_02006b84();

            *bmp |= 1 << childAid;
            sub_02006b98(enabled);
        }
        {
            u8 *macAddress = data_02253B68->childInfo[childAid - 1].macAddress;

            macAddress[0] = p->macAddress[0];
            macAddress[1] = p->macAddress[1];
            macAddress[2] = p->macAddress[2];
            macAddress[3] = p->macAddress[3];
            macAddress[4] = p->macAddress[4];
            macAddress[5] = p->macAddress[5];
        }
        data_02253B68->childInfo[childAid - 1].playerNo = childAid;
        break;
    }
    case 3:
        if (func_ov03_02246E8C(childAid) != 6) {
            MovMbp_DisconnectChildFromBmp(childAid);
        }
        break;
    case 4:
        break;
    case 10: {
        const void *userInfo;

        if (func_ov03_02246FB4() != 2) {
            func_ov03_0224767C(childAid);
            break;
        }
        data_02253B68->state.requestChildBmp |= 1 << childAid;
        func_ov03_02247760(childAid);
        userInfo = sub_02014968(childAid);
        if (userInfo != NULL) {
            sub_020075bc(userInfo, &data_02253B68->childInfo[childAid - 1].user, 0x16);
        }
        break;
    }
    case 5:
        break;
    case 14:
        data_02253B68->state.requestChildBmp &= ~(1 << childAid);
        data_02253B68->state.entryChildBmp |= 1 << childAid;
        if (func_ov03_02246FB4() == 3) {
            func_ov03_02247598(childAid);
        }
        break;
    case 6:
        break;
    case 7:
        data_02253B68->state.downloadChildBmp &= ~(1 << childAid);
        data_02253B68->state.bootableChildBmp |= 1 << childAid;
        break;
    case 8:
        break;
    case 9:
        data_02253B68->state.bootableChildBmp &= ~(1 << childAid);
        data_02253B68->state.rebootChildBmp |= 1 << childAid;
        MBPi_CheckAllReboot();
        break;
    case 11:
        break;
    case 12:
        if (func_ov03_02246FB4() == 4) {
            func_ov03_02246FC8(5);
        } else {
            func_ov03_02246FC8(0);
        }
        if (data_02253B68->fileBufp != NULL) {
            data_02253B68->fileBufp = NULL;
        }
        if (data_02253B68->mbWorkp != NULL) {
            data_02253B68->mbWorkp = NULL;
        }
        break;
    case 13: {
        MBErrorStatus *cb = arg;

        switch (cb->errcode) {
        case 8:
            break;
        case 1:
        case 2:
        case 9:
            func_ov03_02246FC8(7);
            break;
        }
        break;
    }
    default:
        sub_02006fdc();
    }
}
