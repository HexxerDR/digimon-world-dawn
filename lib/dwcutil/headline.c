/* ov03_0222ff90: the highlight on BG 1 of the main screen of the Wi-Fi setup (headline.c of Nintendo's DWC utility). Our own C.
 * One of 20 screens of the highlight's characters is copied into a buffer and loaded at the next VBlank.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"

#define SCREEN_SIZE 0xc0

void func_ov03_0222FF90(Ov03Task *task, void *arg);

char *data_02250600[20] = {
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
void *data_02253A34; /* the buffer */

/* 0x02230080 DWCi_HLlInit */
void func_ov03_02230080(void)
{
    data_02253A34 = func_ov03_0224BB48(SCREEN_SIZE, 4);
    func_ov03_0222FCB8("char/jbBgHl.ncg.l", sub_02003024);
    switch (func_ov03_02233A60()) {
    case 0:
        func_ov03_0222FCB8(data_02250600[0], sub_02003364);
        break;
    case 1:
        func_ov03_0222FCB8(data_02250600[1], sub_02003364);
        break;
    }
}

/* 0x0223006C DWCi_HLlEnd */
void func_ov03_0223006C(void)
{
    func_ov03_0224BAD4(&data_02253A34);
}

/* 0x02230010 DWCi_HLlLoad */
void func_ov03_02230010(s32 index)
{
    void *data = func_ov03_02249F1C(func_ov03_0222FD00(data_02250600[index]), 0, 4);

    sub_020074f0(data, data_02253A34, SCREEN_SIZE);
    func_ov03_02249EE0(data);
    func_ov03_0224CD08(1, func_ov03_0222FF90, 0, 120);
}

/* 0x0222FFF0 DWCi_HLlLoadSet */
void func_ov03_0222FFF0(void)
{
    func_ov03_02230010(func_ov03_02244CA8()->index + 5);
}

/* 0x0222FFD0 DWCi_HLlLoadList */
void func_ov03_0222FFD0(void)
{
    func_ov03_02230010(func_ov03_02244CA8()->index + 2);
}

/* 0x0222FF90 taskLoad */
void func_ov03_0222FF90(Ov03Task *task, void *arg)
{
    sub_02005ce4(data_02253A34, SCREEN_SIZE);
    sub_02003364(data_02253A34, 0, SCREEN_SIZE);
    func_ov03_0224CC54(1, task);
}
