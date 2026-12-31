#include "types.h"

/* DWCi_Auth_AddCommonPostFields (NitroDWC auth_request.c; hgss lib/NitroDWC template written literally,
   sdkver 1/2 in Dawn's older version). */
typedef struct AuthFields {
    char userid[0xe];   /* 0x00 */
    char passwd[7];     /* 0x0e */
    char gamecd[5];     /* 0x15 */
    char makercd[3];    /* 0x1a */
    char unitcd[2];     /* 0x1d */
    char macadr[0xd];   /* 0x1f */
    char lang[3];       /* 0x2c */
    char birth[5];      /* 0x2f */
    char devtime[0xd];  /* 0x34 */
    char bssid[0xd];    /* 0x41 */
    char ssid[0x21];    /* 0x4e */
    char apinfo[0xf];   /* 0x6f */
    u16 devname[0xb];   /* 0x7e */
} AuthFields;

extern char g_arm9_0212964C[]; /* sFmt_IntInt */
extern char g_arm9_02129658[]; /* "sdkver" */
extern char g_arm9_02129660[]; /* "userid" */
extern char g_arm9_02129668[]; /* "passwd" */
extern char g_arm9_02129670[]; /* "bssid" */
extern char g_arm9_02129678[]; /* "apinfo" */
extern char g_arm9_02129680[]; /* "gamecd" */
extern char g_arm9_02129688[]; /* "makercd" */
extern char g_arm9_02129690[]; /* "unitcd" */
extern char g_arm9_02129698[]; /* "macadr" */
extern char g_arm9_021296A0[]; /* "lang" */
extern char g_arm9_021296A8[]; /* "birth" */
extern char g_arm9_021296B0[]; /* "devtime" */
extern char g_arm9_021296B8[]; /* "devname" */
extern char g_arm9_021296C0[]; /* "ssid" */
extern char g_arm9_021296C8[]; /* sFmt_NitroWiFiSDK */
extern char g_arm9_021296E0[]; /* "User-Agent" */
extern char g_arm9_021296EC[]; /* "HTTP_X_GAMECD" */

int func_020048EC(char *dst, u32 len, const char *fmt, ...);           /* OS_SNPrintf */
u32 func_0201DB5C(const char *s);                                     /* strlen */
u32 func_02021BBC(const u16 *s);                                      /* wcslen */
int func_020993C0(void *http, const char *label, const void *data, u32 len); /* DWCi_Http_AddPostItem */
int func_020994F0(void *http, const char *label, const char *value);  /* DWCi_Http_AddHeaderItem */

int func_arm9_02098484(void *http, AuthFields *fields, int withSsid)
{
    char temp[33];
    func_020048EC(temp, 33, g_arm9_0212964C, 1, 2);
    if (func_020993C0(http, g_arm9_02129658, temp, func_0201DB5C(temp))) {
        return 0;
    }
    if (func_020993C0(http, g_arm9_02129660, fields->userid, func_0201DB5C(fields->userid))) {
        return 0;
    }
    if (func_020993C0(http, g_arm9_02129668, fields->passwd, func_0201DB5C(fields->passwd))) {
        return 0;
    }
    if (func_020993C0(http, g_arm9_02129670, fields->bssid, func_0201DB5C(fields->bssid))) {
        return 0;
    }
    if (func_020993C0(http, g_arm9_02129678, fields->apinfo, func_0201DB5C(fields->apinfo))) {
        return 0;
    }
    if (func_020993C0(http, g_arm9_02129680, fields->gamecd, func_0201DB5C(fields->gamecd))) {
        return 0;
    }
    if (func_020993C0(http, g_arm9_02129688, fields->makercd, func_0201DB5C(fields->makercd))) {
        return 0;
    }
    if (func_020993C0(http, g_arm9_02129690, fields->unitcd, func_0201DB5C(fields->unitcd))) {
        return 0;
    }
    if (func_020993C0(http, g_arm9_02129698, fields->macadr, func_0201DB5C(fields->macadr))) {
        return 0;
    }
    if (func_020993C0(http, g_arm9_021296A0, fields->lang, func_0201DB5C(fields->lang))) {
        return 0;
    }
    if (func_020993C0(http, g_arm9_021296A8, fields->birth, func_0201DB5C(fields->birth))) {
        return 0;
    }
    if (func_020993C0(http, g_arm9_021296B0, fields->devtime, func_0201DB5C(fields->devtime))) {
        return 0;
    }
    if (func_020993C0(http, g_arm9_021296B8, fields->devname, func_02021BBC(fields->devname) * 2)) {
        return 0;
    }
    if (withSsid == 1) {
        if (func_020993C0(http, g_arm9_021296C0, fields->ssid, func_0201DB5C(fields->ssid))) {
            return 0;
        }
    }
    func_020048EC(temp, 33, g_arm9_021296C8, 1, 2);
    if (func_020994F0(http, g_arm9_021296E0, temp)) {
        return 0;
    }
    return func_020994F0(http, g_arm9_021296EC, fields->gamecd) == 0;
}
