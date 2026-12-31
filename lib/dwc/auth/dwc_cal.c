/* dwc_cal of the DWC library (NitroDWC): what a request tells the authentication server about the player, the console and the
 * access point, and the form fields made from it.
 * Our own C (02098484, 020987D0); DWC_Auth_GetCalInfoFromNVRAM 02098A90 from the public code of hgss, lib/NitroDWC/src/auth_request.c
 * (DWCi_Auth_FormatFieldsFromBM), with the types of ntrtwl. Name of the file and of the functions after pokebw2,
 * lib/dwc/src/auth/dwc_auth.c, which says that they are an object file of their own, dwc_cal.o. */
#include <nitro.h>
#include <nitroWiFi.h>
#include <nitroWiFi/wcm_cpsif.h>
#include <string.h>
#include <auth/dwc_auth.h>
#include <auth/dwc_cal.h>
#include <ac/dwc_ac_wepkey.h>

/* game code and maker code in the ROM header that the card leaves in the main memory */
#define ROM_GAME_CODE  ((const u8 *)(HW_ROM_HEADER_BUF + 0x0c))
#define ROM_MAKER_CODE ((const u8 *)(HW_ROM_HEADER_BUF + 0x10))

/* the headers of ntrtwl have no wchar.h */
extern u32 wcslen(const u16 * s);

BOOL DWC_Auth_GetCalInfoFromNVRAM (DWCCalInfo * info)
{
    DWCWiFiInfo user;

    DWCi_BM_GetWiFiInfo(&user);
    return DWC_Auth_GetCalInfoFromWiFiInfo(info, &user);
}

BOOL DWC_Auth_GetCalInfoFromWiFiInfo (DWCCalInfo * info, const DWCWiFiInfo * user)
{
    OSOwnerInfo owner;
    RTCDate date;
    RTCTime time;
    u8 mac[6];
    u16 essidLen;
    int i;
    u8 * source;
    OSIntrMode irq;
    u8 * ap;
    u8 * essid;
    char * cursor;

    MI_CpuClear8(info, sizeof(DWCCalInfo));
    if (user->attestedUserId != 0) {
        OS_SNPrintf(info->userid, sizeof(info->userid), "%013llu", user->attestedUserId);
    } else {
        OS_SNPrintf(info->userid, sizeof(info->userid), "%013llu", user->notAttestedId);
    }
    OS_SNPrintf(info->passwd, sizeof(info->passwd), "%03u", user->pass);
    if (*ROM_GAME_CODE == 0) {
        OS_Terminate();
    }
    MI_CpuCopy8(ROM_GAME_CODE, info->gamecd, 4);
    if (*ROM_MAKER_CODE == 0) {
        OS_Terminate();
    }
    MI_CpuCopy8(ROM_MAKER_CODE, info->makercd, 2);
    info->unitcd[0] = '0';
    OS_GetMacAddress(mac);
    source = mac;
    cursor = info->macadr;
    for (i = 0; i < 6; i++, source++, cursor += 2) {
        OS_SPrintf(cursor, "%02x", *source);
    }
    OS_GetOwnerInfo(&owner);
    if (owner.language > 6) {
        owner.language = 1;
    }
    OS_SNPrintf(info->lang, sizeof(info->lang), "%02x", owner.language);
    MI_CpuCopy8(owner.nickName, info->devname, 20);
    OS_SNPrintf(info->birth, sizeof(info->birth), "%02x%02x", owner.birthday.month, owner.birthday.day);
    if (RTC_GetDate(&date) != RTC_RESULT_SUCCESS || RTC_GetTime(&time) != RTC_RESULT_SUCCESS) {
        return FALSE;
    }
    OS_SNPrintf(info->devtime, sizeof(info->devtime), "%02d%02d%02d%02d%02d%02d", date.year, date.month, date.day, time.hour, time.minute, time.second);
    irq = OS_DisableInterrupts();
    ap = WCM_GetApMacAddress();
    DC_InvalidateRange(ap, 6);
    if (!ap) {
        OS_RestoreInterrupts(irq);
        return FALSE;
    }
    for (i = 0, cursor = info->bssid; i < 6; i++, cursor += 2) {
        OS_SPrintf(cursor, "%02x", ap[i]);
    }
    OS_SNPrintf(info->apinfo, 14, "%02d:0000000-00", DWC_AC_GetApType());
    essid = WCM_GetApEssid(&essidLen);
    DC_InvalidateRange(essid, 32);
    if (!essid) {
        OS_RestoreInterrupts(irq);
        return FALSE;
    }
    DWCi_AC_GetPostalCode(essid, (u8 *)&info->apinfo[3]);
    MI_CpuCopy8(essid, info->ssid, 32);
    OS_RestoreInterrupts(irq);
    return TRUE;
}

BOOL DWC_Auth_SetCalInfoToHttp (DWCHttp * http, DWCCalInfo * info, BOOL sendSsid)
{
    char temp[33];

    OS_SNPrintf(temp, sizeof(temp), "%03d%03d", 1, 2);
    if (DWC_Http_Add_PostBase64Item(http, "sdkver", temp, strlen(temp))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(http, "userid", info->userid, strlen(info->userid))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(http, "passwd", info->passwd, strlen(info->passwd))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(http, "bssid", info->bssid, strlen(info->bssid))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(http, "apinfo", info->apinfo, strlen(info->apinfo))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(http, "gamecd", info->gamecd, strlen(info->gamecd))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(http, "makercd", info->makercd, strlen(info->makercd))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(http, "unitcd", info->unitcd, strlen(info->unitcd))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(http, "macadr", info->macadr, strlen(info->macadr))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(http, "lang", info->lang, strlen(info->lang))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(http, "birth", info->birth, strlen(info->birth))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(http, "devtime", info->devtime, strlen(info->devtime))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(http, "devname", (const char *)info->devname, wcslen(info->devname) * 2)) {
        return FALSE;
    }
    if (sendSsid == TRUE) {
        if (DWC_Http_Add_PostBase64Item(http, "ssid", info->ssid, strlen(info->ssid))) {
            return FALSE;
        }
    }
    OS_SNPrintf(temp, sizeof(temp), "Nitro WiFi SDK/%d.%d", 1, 2);
    if (DWC_Http_Add_HeaderItem(http, "User-Agent", temp)) {
        return FALSE;
    }
    return DWC_Http_Add_HeaderItem(http, "HTTP_X_GAMECD", info->gamecd) == 0;
}
