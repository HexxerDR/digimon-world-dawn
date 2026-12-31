/* ov03_02244130: the console's Wi-Fi settings as the Wi-Fi setup screen edits them (setting.c of Nintendo's DWC utility). Our own C,
 * but for six functions:
 * Public code: pokebw2, lib/dwcutilui/src/setting.c for 0x02244450, 0x022449F8, 0x02244A1C, 0x02244A40, 0x02244A64 and 0x02244A80, with
 * our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

#define PAGES 4
#define CONNECTIONS 3

typedef struct {
    Ov03Connection connection;
    u8 wifi[14]; /* 0xf0: the packed Wi-Fi ID, in the first two pages */
    u16 crc; /* 0xfe */
} Ov03Page; /* DWCMemPage */

/* Ov03SettingsEdit with the type of its first field: with bytes there, as ov03_util.h has it, the code is not the ROM's */
typedef struct {
    Ov03Connection connection;
    u8 netmask[4]; /* 0xf0 */
    u8 index; /* 0xf4 */
    u8 autoAddress; /* 0xf5 */
    u8 autoDns; /* 0xf6 */
} Ov03Edit;

typedef struct {
    Ov03Page pages[PAGES];
    Ov03Edit edit; /* 0x400 */
    u16 crcTable[256]; /* 0x4f8 */
} Ov03Settings;

/* What the setups give, only the fields that are known here */
typedef struct {
    u8 wep40Key[4][6];
    u8 wep40Ssid[33]; /* 0x18 */
    u8 wep104Key[4][14]; /* 0x39 */
    u8 wep104Ssid[33]; /* 0x71 */
} Ov03AossResult; /* AOSS_SECURE_INFO */

typedef struct {
    u8 ssid[0x20];
    s32 wepMode; /* 0x20 */
    s32 unk24;
    u8 wepKey[4][0x20]; /* 0x28 */
} Ov03RakuResult; /* ATERMApConfigParam */

const u8 data_02250104[4] = { 0, 0, 0, 0 }; /* no address: DHCP gives it */

Ov03Settings *data_02253B50;

s32 func_ov03_02244130(u32 digit);
void func_ov03_022441DC(s32 index);

/* 0x02244CD0 DWCi_SETTIGNlInit */
void func_ov03_02244CD0(void)
{
    data_02253B50 = func_ov03_0224BB48(sizeof(Ov03Settings), 32);
    sub_02019420(data_02253B50->crcTable, 0xa001);
    sub_020a9810(data_02253B50);
}

/* 0x02244CBC DWCi_SETTIGNlEnd */
void func_ov03_02244CBC(void)
{
    func_ov03_0224BAD4(&data_02253B50);
}

/* 0x02244CA8 DWCi_SETTIGNlGet */
Ov03SettingsEdit *func_ov03_02244CA8(void)
{
    return (Ov03SettingsEdit *)&data_02253B50->edit;
}

/* 0x02244C94 DWCi_SETTINGlSetIpAuto */
void func_ov03_02244C94(BOOL autoAddress)
{
    data_02253B50->edit.autoAddress = autoAddress;
}

/* 0x02244C80 DWCi_SETTINGlSetDnsAuto */
void func_ov03_02244C80(BOOL autoDns)
{
    data_02253B50->edit.autoDns = autoDns;
}

/* 0x02244C48 DWCi_SETTINGlSetSsid */
void func_ov03_02244C48(const u8 *ssid)
{
    sub_020075bc(ssid, data_02253B50->edit.connection.ssid, 0x20);
    data_02253B50->edit.connection.setType = OV03_SETUP_BY_HAND;
}

/* 0x02244A9C DWCi_SETTINGlSetWep: 10, 26 or 32 characters are hex digits, any other number is the key itself */
void func_ov03_02244A9C(const u8 *key)
{
    s32 i;
    s32 length;
    u8 *dest;

    sub_02007528(data_02253B50->edit.connection.wepKey[0], 0, 0x10);
    length = func_ov03_0224C8E8(key, 0x20);
    switch (length) {
    case 0:
    case 10:
    case 26:
    case 32:
        data_02253B50->edit.connection.wepNotation = 0;
        dest = data_02253B50->edit.connection.wepKey[0];
        for (i = 0; i < length; i += 2, dest++) {
            *dest = (func_ov03_02244130(key[i]) << 4) + func_ov03_02244130(key[i + 1]);
        }
        break;
    default:
        data_02253B50->edit.connection.wepNotation = 1;
        sub_020075bc(key, data_02253B50->edit.connection.wepKey[0], 0x10);
        break;
    }
    switch (length) {
    case 0:
        data_02253B50->edit.connection.wepMode = OV03_WEP_NONE;
        break;
    case 5:
    case 10:
        data_02253B50->edit.connection.wepMode = OV03_WEP_40;
        break;
    case 13:
    case 26:
        data_02253B50->edit.connection.wepMode = OV03_WEP_104;
        break;
    default:
        data_02253B50->edit.connection.wepMode = OV03_WEP_128;
        break;
    }
}

/* 0x02244A80 DWCi_SETTINGlSetIp (public code, as the next four) */
void func_ov03_02244A80(const u8 *digits)
{
    func_ov03_0224414C(digits, data_02253B50->edit.connection.ip);
}

/* 0x02244A64 DWCi_SETTINGlSetNetMask */
void func_ov03_02244A64(const u8 *digits)
{
    func_ov03_0224414C(digits, data_02253B50->edit.netmask);
}

/* 0x02244A40 DWCi_SETTINGlSetGateway */
void func_ov03_02244A40(const u8 *digits)
{
    func_ov03_0224414C(digits, data_02253B50->edit.connection.gateway);
}

/* 0x02244A1C DWCi_SETTINGlSetDnsP */
void func_ov03_02244A1C(const u8 *digits)
{
    func_ov03_0224414C(digits, data_02253B50->edit.connection.dns[0]);
}

/* 0x022449F8 DWCi_SETTINGlSetDnsS */
void func_ov03_022449F8(const u8 *digits)
{
    func_ov03_0224414C(digits, data_02253B50->edit.connection.dns[1]);
}

/* 0x022449D4 DWCi_SETTINGlGetSsid */
void func_ov03_022449D4(u8 *ssid)
{
    sub_020075bc(data_02253B50->edit.connection.ssid, ssid, 0x20);
}

/* 0x02244990 DWCi_SETTINGlGetIp */
void func_ov03_02244990(u8 *digits)
{
    const u8 *address = data_02253B50->edit.connection.ip;

    sub_02004934(digits, "%3d%3d%3d%3d", address[0], address[1], address[2], address[3]);
}

/* 0x0224494C DWCi_SETTINGlGetNetMask */
void func_ov03_0224494C(u8 *digits)
{
    const u8 *address = data_02253B50->edit.netmask;

    sub_02004934(digits, "%3d%3d%3d%3d", address[0], address[1], address[2], address[3]);
}

/* 0x02244900 DWCi_SETTINGlGetGateway */
void func_ov03_02244900(u8 *digits)
{
    const u8 *address = data_02253B50->edit.connection.gateway;

    sub_02004934(digits, "%3d%3d%3d%3d", address[0], address[1], address[2], address[3]);
}

/* 0x022448B4 DWCi_SETTINGlGetDnsP */
void func_ov03_022448B4(u8 *digits)
{
    const u8 *address = data_02253B50->edit.connection.dns[0];

    sub_02004934(digits, "%3d%3d%3d%3d", address[0], address[1], address[2], address[3]);
}

/* 0x02244868 DWCi_SETTINGlGetDnsS */
void func_ov03_02244868(u8 *digits)
{
    const u8 *address = data_02253B50->edit.connection.dns[1];

    sub_02004934(digits, "%3d%3d%3d%3d", address[0], address[1], address[2], address[3]);
}

/* 0x02244850 DWCi_SETTINGlGetSetType */
u8 func_ov03_02244850(s32 index)
{
    return data_02253B50->pages[index].connection.setType;
}

/* 0x02244768 DWCi_SETTINGlSetSetting */
void func_ov03_02244768(s32 index)
{
    Ov03Settings *settings = data_02253B50;
    Ov03Page *page = &settings->pages[index];

    settings->edit.connection = page->connection;
    settings->edit.index = index;
    if (sub_0201a1c0(page->connection.ip, data_02250104, 4) != 0) {
        data_02253B50->edit.autoAddress = FALSE;
    } else {
        data_02253B50->edit.autoAddress = TRUE;
    }
    if (sub_0201a1c0(page->connection.dns[0], data_02250104, 4) != 0 ||
        sub_0201a1c0(page->connection.dns[1], data_02250104, 4) != 0) {
        data_02253B50->edit.autoDns = FALSE;
    } else {
        data_02253B50->edit.autoDns = TRUE;
    }
    sub_020a9658(page->connection.netmask, data_02253B50->edit.netmask);
}

/* 0x02244680 DWCi_SETTINGlSet */
void func_ov03_02244680(void)
{
    Ov03Edit *edit =&data_02253B50->edit;
    Ov03Page *page = &data_02253B50->pages[edit->index];

    page->connection = edit->connection;
    if (edit->autoAddress) {
        sub_02007528(page->connection.ip, 0, 4);
        sub_02007528(page->connection.gateway, 0, 4);
        page->connection.netmask = 0;
    } else {
        sub_020075bc(edit->connection.ip, page->connection.ip, 4);
        sub_020075bc(edit->connection.gateway, page->connection.gateway, 4);
        page->connection.netmask = sub_020a9688(edit->netmask);
    }
    if (edit->autoDns) {
        sub_02007528(page->connection.dns, 0, 8);
    } else {
        sub_020075bc(edit->connection.dns, page->connection.dns, 8);
    }
    func_ov03_022441DC(edit->index);
}

/* 0x02244568 DWCi_SETTINGlSetRaku */
void func_ov03_02244568(const void *result)
{
    const Ov03RakuResult *config = result;
    Ov03Edit *edit =&data_02253B50->edit;
    s32 length;
    s32 i;

    sub_02007528(edit, 0, 0xef);
    sub_020075bc(config->ssid, edit->connection.ssid, 0x20);
    switch (config->wepMode) {
    case 1:
        edit->connection.wepMode = OV03_WEP_40;
        length = 5;
        break;
    case 2:
        edit->connection.wepMode = OV03_WEP_104;
        length = 13;
        break;
    case 3:
        edit->connection.wepMode = OV03_WEP_128;
        length = 16;
        break;
    default:
        edit->connection.wepMode = OV03_WEP_NONE;
        length = 0;
        break;
    }
    edit->connection.wepNotation = 0;
    for (i = 0; i < 4; i++) {
        sub_020075bc(config->wepKey[i], edit->connection.wepKey[i], length);
    }
    edit->connection.setType = OV03_SETUP_RAKU;
    sub_02007528(edit->netmask, 0, 4);
    edit->autoAddress = TRUE;
    edit->autoDns = TRUE;
    func_ov03_02244680();
}

/* 0x02244450 DWCi_SETTINGlSetAoss (public code) */
void func_ov03_02244450(const void *keys)
{
    const Ov03AossResult *result = keys;
    Ov03Edit *edit =&data_02253B50->edit;

    sub_02007528(edit, 0, 0xef);
    sub_020075bc(result->wep40Key[0], edit->connection.wep2[0], 5);
    sub_020075bc(result->wep40Key[1], edit->connection.wep2[1], 5);
    sub_020075bc(result->wep40Key[2], edit->connection.wep2[2], 5);
    sub_020075bc(result->wep40Key[3], edit->connection.wep2[3], 5);
    sub_020075bc(result->wep40Ssid, edit->connection.aossSsid, 0x20);
    sub_020075bc(result->wep104Key[0], edit->connection.wepKey[0], 13);
    sub_020075bc(result->wep104Key[1], edit->connection.wepKey[1], 13);
    sub_020075bc(result->wep104Key[2], edit->connection.wepKey[2], 13);
    sub_020075bc(result->wep104Key[3], edit->connection.wepKey[3], 13);
    sub_020075bc(result->wep104Ssid, edit->connection.ssid, 0x20);
    edit->connection.wepMode = OV03_WEP_104;
    edit->connection.wepNotation = 0;
    edit->connection.setType = OV03_SETUP_AOSS;
    sub_02007528(edit->netmask, 0, 4);
    edit->autoAddress = TRUE;
    edit->autoDns = TRUE;
    func_ov03_02244680();
}

/* 0x02244440 DWCi_SETTINGlGetMemMap */
Ov03Settings *func_ov03_02244440(void)
{
    return data_02253B50;
}

/* 0x022443FC DWCi_SETTINGlErasePage */
void func_ov03_022443FC(s32 index)
{
    Ov03Page *page = &data_02253B50->pages[index];

    sub_02007528(page, 0, 0xef);
    page->connection.setType = OV03_SETUP_NONE;
    func_ov03_022441DC(index);
}

/* 0x0224434C DWCi_SETTINGlEraseAll: with a new Wi-Fi ID */
void func_ov03_0224434C(void)
{
    Ov03WiFiInfo info;
    const u8 *packed;
    s32 i;

    sub_02007444(0, data_02253B50->pages, sizeof(data_02253B50->pages));
    for (i = 0; i < CONNECTIONS; i++) {
        data_02253B50->pages[i].connection.setType = OV03_SETUP_NONE;
    }
    sub_020aa24c(&info);
    packed = sub_020a8dd8(&info);
    for (i = 0; i < 2; i++) {
        sub_020075bc(packed, data_02253B50->pages[i].wifi, 14);
    }
    for (i = 0; i < PAGES; i++) {
        func_ov03_022441DC(i);
    }
}

/* 0x022441DC write: saves a page, and the first two pages, which hold the connections in use, if that changes */
void func_ov03_022441DC(s32 index)
{
    u8 setType = data_02253B50->pages[index].connection.setType;
    u32 bit = 1 << index;
    BOOL used = FALSE;
    BOOL write[PAGES];
    void *work;
    s32 i;

    sub_02007528(write, 0, sizeof(write));
    write[index] = TRUE;
    if (index <= 2) {
        if (data_02253B50->pages[0].connection.state & bit) {
            used = TRUE;
        }
        if (setType == OV03_SETUP_NONE && used) {
            data_02253B50->pages[0].connection.state &= ~bit;
            data_02253B50->pages[1].connection.state &= ~bit;
            write[1] = TRUE;
            write[0] = TRUE;
        } else if (setType != OV03_SETUP_NONE && !used) {
            data_02253B50->pages[0].connection.state |= bit;
            data_02253B50->pages[1].connection.state |= bit;
            write[1] = TRUE;
            write[0] = TRUE;
        }
    }
    for (i = 0; i < PAGES; i++) {
        if (write[i]) {
            data_02253B50->pages[i].crc = sub_020192e8(data_02253B50->crcTable, &data_02253B50->pages[i], 0xfe);
        }
    }
    work = func_ov03_0224BB48(0x100, 32);
    sub_020a9784(data_02253B50, write, work);
    func_ov03_0224BAD4(&work);
}

/* 0x0224414C DWCi_SETTINGlConvAddress */
void func_ov03_0224414C(const u8 *digits, u8 *address)
{
    u8 number[4];
    s32 i;
    s32 j;

    sub_02007528(number, 0, sizeof(number));
    for (i = 0; i < 4; i++) {
        sub_020075bc(digits + i * 3, number, 3);
        for (j = 0; j < 3; j++) {
            if (number[j] != '\0') {
                break;
            }
            number[j] = ' ';
        }
        address[i] = sub_0201fb80(number);
    }
}

/* 0x02244130 ascii2hex */
s32 func_ov03_02244130(u32 digit)
{
    if (digit <= '9') {
        return digit - '0';
    }
    if (digit <= 'F') {
        return digit - 'A' + 10;
    }
    return digit - 'a' + 10;
}
