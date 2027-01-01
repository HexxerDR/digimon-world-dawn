/* setting.c (ov03, 0x02244130): the console's Wi-Fi settings as the Wi-Fi setup screen edits them (setting.c of Nintendo's DWC utility). Our own C,
 * but for six functions:
 * Public code: pokebw2, lib/dwcutilui/src/setting.c for 0x02244450, 0x022449F8, 0x02244A1C, 0x02244A40, 0x02244A64 and 0x02244A80, with
 * our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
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
    s32 wepKeyId;
    u8 wepKey[4][0x20]; /* 0x28 */
} Ov03RakuResult; /* ATERMApConfigParam */

/* 0x02250104 */
const u8 SETTING_NONE[4] = { 0, 0, 0, 0 }; /* no address: DHCP gives it */

/* 0x02253B50 */
Ov03Settings *MemSet;

s32 ascii2hex(u32 digit);
void setting_write(s32 index);

/* 0x02244CD0 DWCi_SETTIGNlInit */
void DWCi_SETTIGNlInit(void)
{
    MemSet = DWCi_HEAPlAlloc(sizeof(Ov03Settings), 32);
    MATHi_CRC16InitTableRev(MemSet->crcTable, 0xa001);
    DWCi_BACKUPlRead(MemSet);
}

/* 0x02244CBC DWCi_SETTIGNlEnd */
void DWCi_SETTIGNlEnd(void)
{
    DWCi_HEAPlFree_(&MemSet);
}

/* 0x02244CA8 DWCi_SETTIGNlGet */
Ov03SettingsEdit *DWCi_SETTIGNlGet(void)
{
    return (Ov03SettingsEdit *)&MemSet->edit;
}

/* 0x02244C94 DWCi_SETTINGlSetIpAuto */
void DWCi_SETTINGlSetIpAuto(BOOL autoAddress)
{
    MemSet->edit.autoAddress = autoAddress;
}

/* 0x02244C80 DWCi_SETTINGlSetDnsAuto */
void DWCi_SETTINGlSetDnsAuto(BOOL autoDns)
{
    MemSet->edit.autoDns = autoDns;
}

/* 0x02244C48 DWCi_SETTINGlSetSsid */
void DWCi_SETTINGlSetSsid(const u8 *ssid)
{
    MI_CpuCopy8(ssid, MemSet->edit.connection.ssid, 0x20);
    MemSet->edit.connection.setType = OV03_SETUP_BY_HAND;
}

/* 0x02244A9C DWCi_SETTINGlSetWep: 10, 26 or 32 characters are hex digits, any other number is the key itself */
void DWCi_SETTINGlSetWep(const u8 *key)
{
    s32 i;
    s32 length;
    u8 *dest;

    MI_CpuFill8(MemSet->edit.connection.wepKey[0], 0, 0x10);
    length = DWCi_STRlNLen(key, 0x20);
    switch (length) {
    case 0:
    case 10:
    case 26:
    case 32:
        MemSet->edit.connection.wepNotation = 0;
        dest = MemSet->edit.connection.wepKey[0];
        for (i = 0; i < length; i += 2, dest++) {
            *dest = (ascii2hex(key[i]) << 4) + ascii2hex(key[i + 1]);
        }
        break;
    default:
        MemSet->edit.connection.wepNotation = 1;
        MI_CpuCopy8(key, MemSet->edit.connection.wepKey[0], 0x10);
        break;
    }
    switch (length) {
    case 0:
        MemSet->edit.connection.wepMode = OV03_WEP_NONE;
        break;
    case 5:
    case 10:
        MemSet->edit.connection.wepMode = OV03_WEP_40;
        break;
    case 13:
    case 26:
        MemSet->edit.connection.wepMode = OV03_WEP_104;
        break;
    default:
        MemSet->edit.connection.wepMode = OV03_WEP_128;
        break;
    }
}

/* 0x02244A80 DWCi_SETTINGlSetIp (public code, as the next four) */
void DWCi_SETTINGlSetIp(const u8 *digits)
{
    DWCi_SETTINGlConvAddress(digits, MemSet->edit.connection.ip);
}

/* 0x02244A64 DWCi_SETTINGlSetNetMask */
void DWCi_SETTINGlSetNetMask(const u8 *digits)
{
    DWCi_SETTINGlConvAddress(digits, MemSet->edit.netmask);
}

/* 0x02244A40 DWCi_SETTINGlSetGateway */
void DWCi_SETTINGlSetGateway(const u8 *digits)
{
    DWCi_SETTINGlConvAddress(digits, MemSet->edit.connection.gateway);
}

/* 0x02244A1C DWCi_SETTINGlSetDnsP */
void DWCi_SETTINGlSetDnsP(const u8 *digits)
{
    DWCi_SETTINGlConvAddress(digits, MemSet->edit.connection.dns[0]);
}

/* 0x022449F8 DWCi_SETTINGlSetDnsS */
void DWCi_SETTINGlSetDnsS(const u8 *digits)
{
    DWCi_SETTINGlConvAddress(digits, MemSet->edit.connection.dns[1]);
}

/* 0x022449D4 DWCi_SETTINGlGetSsid */
void DWCi_SETTINGlGetSsid(u8 *ssid)
{
    MI_CpuCopy8(MemSet->edit.connection.ssid, ssid, 0x20);
}

/* 0x02244990 DWCi_SETTINGlGetIp */
void DWCi_SETTINGlGetIp(u8 *digits)
{
    const u8 *address = MemSet->edit.connection.ip;

    OS_SPrintf(digits, "%3d%3d%3d%3d", address[0], address[1], address[2], address[3]);
}

/* 0x0224494C DWCi_SETTINGlGetNetMask */
void DWCi_SETTINGlGetNetMask(u8 *digits)
{
    const u8 *address = MemSet->edit.netmask;

    OS_SPrintf(digits, "%3d%3d%3d%3d", address[0], address[1], address[2], address[3]);
}

/* 0x02244900 DWCi_SETTINGlGetGateway */
void DWCi_SETTINGlGetGateway(u8 *digits)
{
    const u8 *address = MemSet->edit.connection.gateway;

    OS_SPrintf(digits, "%3d%3d%3d%3d", address[0], address[1], address[2], address[3]);
}

/* 0x022448B4 DWCi_SETTINGlGetDnsP */
void DWCi_SETTINGlGetDnsP(u8 *digits)
{
    const u8 *address = MemSet->edit.connection.dns[0];

    OS_SPrintf(digits, "%3d%3d%3d%3d", address[0], address[1], address[2], address[3]);
}

/* 0x02244868 DWCi_SETTINGlGetDnsS */
void DWCi_SETTINGlGetDnsS(u8 *digits)
{
    const u8 *address = MemSet->edit.connection.dns[1];

    OS_SPrintf(digits, "%3d%3d%3d%3d", address[0], address[1], address[2], address[3]);
}

/* 0x02244850 DWCi_SETTINGlGetSetType */
u8 DWCi_SETTINGlGetSetType(s32 index)
{
    return MemSet->pages[index].connection.setType;
}

/* 0x02244768 DWCi_SETTINGlSetSetting */
void DWCi_SETTINGlSetSetting(s32 index)
{
    Ov03Settings *settings = MemSet;
    Ov03Page *page = &settings->pages[index];

    settings->edit.connection = page->connection;
    settings->edit.index = index;
    if (memcmp(page->connection.ip, SETTING_NONE, 4) != 0) {
        MemSet->edit.autoAddress = FALSE;
    } else {
        MemSet->edit.autoAddress = TRUE;
    }
    if (memcmp(page->connection.dns[0], SETTING_NONE, 4) != 0 ||
        memcmp(page->connection.dns[1], SETTING_NONE, 4) != 0) {
        MemSet->edit.autoDns = FALSE;
    } else {
        MemSet->edit.autoDns = TRUE;
    }
    DWCi_BACKUPlConvMaskAddr(page->connection.netmask, MemSet->edit.netmask);
}

/* 0x02244680 DWCi_SETTINGlSet */
void DWCi_SETTINGlSet(void)
{
    Ov03Edit *edit =&MemSet->edit;
    Ov03Page *page = &MemSet->pages[edit->index];

    page->connection = edit->connection;
    if (edit->autoAddress) {
        MI_CpuFill8(page->connection.ip, 0, 4);
        MI_CpuFill8(page->connection.gateway, 0, 4);
        page->connection.netmask = 0;
    } else {
        MI_CpuCopy8(edit->connection.ip, page->connection.ip, 4);
        MI_CpuCopy8(edit->connection.gateway, page->connection.gateway, 4);
        page->connection.netmask = DWCi_BACKUPlConvMaskCidr(edit->netmask);
    }
    if (edit->autoDns) {
        MI_CpuFill8(page->connection.dns, 0, 8);
    } else {
        MI_CpuCopy8(edit->connection.dns, page->connection.dns, 8);
    }
    setting_write(edit->index);
}

/* 0x02244568 DWCi_SETTINGlSetRaku */
void DWCi_SETTINGlSetRaku(const void *result)
{
    const Ov03RakuResult *config = result;
    Ov03Edit *edit =&MemSet->edit;
    s32 length;
    s32 i;

    MI_CpuFill8(edit, 0, 0xef);
    MI_CpuCopy8(config->ssid, edit->connection.ssid, 0x20);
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
        MI_CpuCopy8(config->wepKey[i], edit->connection.wepKey[i], length);
    }
    edit->connection.setType = OV03_SETUP_RAKU;
    MI_CpuFill8(edit->netmask, 0, 4);
    edit->autoAddress = TRUE;
    edit->autoDns = TRUE;
    DWCi_SETTINGlSet();
}

/* 0x02244450 DWCi_SETTINGlSetAoss (public code) */
void DWCi_SETTINGlSetAoss(const void *keys)
{
    const Ov03AossResult *result = keys;
    Ov03Edit *edit =&MemSet->edit;

    MI_CpuFill8(edit, 0, 0xef);
    MI_CpuCopy8(result->wep40Key[0], edit->connection.wep2[0], 5);
    MI_CpuCopy8(result->wep40Key[1], edit->connection.wep2[1], 5);
    MI_CpuCopy8(result->wep40Key[2], edit->connection.wep2[2], 5);
    MI_CpuCopy8(result->wep40Key[3], edit->connection.wep2[3], 5);
    MI_CpuCopy8(result->wep40Ssid, edit->connection.aossSsid, 0x20);
    MI_CpuCopy8(result->wep104Key[0], edit->connection.wepKey[0], 13);
    MI_CpuCopy8(result->wep104Key[1], edit->connection.wepKey[1], 13);
    MI_CpuCopy8(result->wep104Key[2], edit->connection.wepKey[2], 13);
    MI_CpuCopy8(result->wep104Key[3], edit->connection.wepKey[3], 13);
    MI_CpuCopy8(result->wep104Ssid, edit->connection.ssid, 0x20);
    edit->connection.wepMode = OV03_WEP_104;
    edit->connection.wepNotation = 0;
    edit->connection.setType = OV03_SETUP_AOSS;
    MI_CpuFill8(edit->netmask, 0, 4);
    edit->autoAddress = TRUE;
    edit->autoDns = TRUE;
    DWCi_SETTINGlSet();
}

/* 0x02244440 DWCi_SETTINGlGetMemMap */
Ov03Settings *DWCi_SETTINGlGetMemMap(void)
{
    return MemSet;
}

/* 0x022443FC DWCi_SETTINGlErasePage */
void DWCi_SETTINGlErasePage(s32 index)
{
    Ov03Page *page = &MemSet->pages[index];

    MI_CpuFill8(page, 0, 0xef);
    page->connection.setType = OV03_SETUP_NONE;
    setting_write(index);
}

/* 0x0224434C DWCi_SETTINGlEraseAll: with a new Wi-Fi ID */
void DWCi_SETTINGlEraseAll(void)
{
    Ov03WiFiInfo info;
    const u8 *packed;
    s32 i;

    MIi_CpuClear16(0, MemSet->pages, sizeof(MemSet->pages));
    for (i = 0; i < CONNECTIONS; i++) {
        MemSet->pages[i].connection.setType = OV03_SETUP_NONE;
    }
    DWCi_AUTH_GetNewWiFiInfo(&info);
    packed = DWCi_BACKUPlConvWifiInfo(&info);
    for (i = 0; i < 2; i++) {
        MI_CpuCopy8(packed, MemSet->pages[i].wifi, 14);
    }
    for (i = 0; i < PAGES; i++) {
        setting_write(i);
    }
}

/* 0x022441DC write: saves a page, and the first two pages, which hold the connections in use, if that changes */
void setting_write(s32 index)
{
    u8 setType = MemSet->pages[index].connection.setType;
    u32 bit = 1 << index;
    BOOL used = FALSE;
    BOOL write[PAGES];
    void *work;
    s32 i;

    MI_CpuFill8(write, 0, sizeof(write));
    write[index] = TRUE;
    if (index <= 2) {
        if (MemSet->pages[0].connection.state & bit) {
            used = TRUE;
        }
        if (setType == OV03_SETUP_NONE && used) {
            MemSet->pages[0].connection.state &= ~bit;
            MemSet->pages[1].connection.state &= ~bit;
            write[1] = TRUE;
            write[0] = TRUE;
        } else if (setType != OV03_SETUP_NONE && !used) {
            MemSet->pages[0].connection.state |= bit;
            MemSet->pages[1].connection.state |= bit;
            write[1] = TRUE;
            write[0] = TRUE;
        }
    }
    for (i = 0; i < PAGES; i++) {
        if (write[i]) {
            MemSet->pages[i].crc = MATH_CalcCRC16(MemSet->crcTable, &MemSet->pages[i], 0xfe);
        }
    }
    work = DWCi_HEAPlAlloc(0x100, 32);
    DWCi_BACKUPlWritePage(MemSet, write, work);
    DWCi_HEAPlFree_(&work);
}

/* 0x0224414C DWCi_SETTINGlConvAddress */
void DWCi_SETTINGlConvAddress(const u8 *digits, u8 *address)
{
    u8 number[4];
    s32 i;
    s32 j;

    MI_CpuFill8(number, 0, sizeof(number));
    for (i = 0; i < 4; i++) {
        MI_CpuCopy8(digits + i * 3, number, 3);
        for (j = 0; j < 3; j++) {
            if (number[j] != '\0') {
                break;
            }
            number[j] = ' ';
        }
        address[i] = atol(number);
    }
}

/* 0x02244130 ascii2hex */
s32 ascii2hex(u32 digit)
{
    if (digit <= '9') {
        return digit - '0';
    }
    if (digit <= 'F') {
        return digit - 'A' + 10;
    }
    return digit - 'a' + 10;
}
