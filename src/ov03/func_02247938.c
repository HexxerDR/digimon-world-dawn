#include "types.h"

// DWCi_MOV_MBP_Init (DWC utility multiboot parent; pokebw2 dwc_mov_mbp.c template, older version that reads
// the owner info itself)

typedef struct {
    u8 favoriteColor : 4;
    u8 playerNo : 4;
    u8 nameLength;
    u16 name[10];
} MBUserInfo;

typedef struct {
    u8 language;
    u8 favoriteColor;
    u8 pad2[2];
    u16 nickName[10];
    u16 nickNameLength;
    u8 pad1a[0x3a];
} OSOwnerInfo;

typedef struct {
    u16 h[7];
} MovMbpState;

typedef struct {
    MovMbpState state;
    u8 pad[0x10040 - sizeof(MovMbpState)];
    u8 mbWork[0x1b140 - 0x10040];
    void *mbWorkp;
} MovMbpWork;

extern MovMbpWork *data_02253B68;
extern u8 data_02246FDC[];

void sub_02006d84(OSOwnerInfo *);
void sub_020075bc(const void *, void *, u32);
s32 sub_02016b10(void *, MBUserInfo *, s32, s32, s32);
void sub_02006fdc(void);
void sub_020169fc(s32, s32);
void sub_02014a04(void *);
void sub_02246fc8(s32);

void func_ov03_02247938(s32 ggid, s32 tgid)
{
    OSOwnerInfo info;
    MBUserInfo user;

    sub_02006d84(&info);
    user.favoriteColor = info.favoriteColor;
    user.nameLength = info.nickNameLength;
    sub_020075bc(info.nickName, user.name, info.nickNameLength * 2);
    user.playerNo = 0;
    {
        MovMbpState state = { 0 };
        data_02253B68->state = state;
    }
    data_02253B68->mbWorkp = data_02253B68->mbWork;
    if (sub_02016b10(data_02253B68->mbWorkp, &user, ggid, tgid, 2) != 0) {
        sub_02006fdc();
    }
    sub_020169fc(0x100, 1);
    sub_02014a04(data_02246FDC);
    sub_02246fc8(1);
}
