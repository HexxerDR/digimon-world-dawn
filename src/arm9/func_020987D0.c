#include "types.h"

/* DWCi_Auth_FormatFields (NitroDWC auth_request.c; older than the hgss template: no AP type clamp,
   date and time read separately, the ESSID handed to 0x0209697C) */
typedef struct AuthWiFiInfoWords_020987D0 {
    unsigned long long userId;        /* 0x00 */
    unsigned long long pseudoUserId;  /* 0x08 */
    u16 password;        /* 0x10 */
} AuthWiFiInfoWords_020987D0;

typedef struct AuthDate_020987D0 {
    u32 year, month, day, week;
} AuthDate_020987D0;

typedef struct AuthTime_020987D0 {
    u32 hour, minute, second;
} AuthTime_020987D0;

extern void sub_02007528(void *a, u8 b, u32 c);
extern int func_arm9_020048EC(char *dst, u32 len, const char *fmt, ...);
extern void sub_02006FDC(void);
extern void func_020075BC(const void *src, void *dst, u32 len);
extern void sub_02006E00(u8 *mac);
extern int sub_02004934(char *dst, const char *fmt, ...);
extern void sub_02006D84(void *owner);
extern s32 sub_0200E760(AuthDate_020987D0 *date);
extern s32 sub_0200E6A0(AuthTime_020987D0 *time);
extern s32 func_02006B84(void);
extern u8 *sub_020852CC(void);
extern void sub_02005CAC(void *a, u32 b);
extern void func_02006B98(s32 irq);
extern u32 sub_02093E40(void);
extern char *sub_0208525C(u16 *len);
extern void sub_0209697C(char *essid, char *out);
extern char data_021296FC[];
extern char data_02129704[];
extern char data_0212970C[];
extern char data_02129714[];
extern char data_02129720[];
extern char data_0212973C[];

int func_arm9_020987D0(void *fields, void *wifiInfo) {
    char owner[84];
    AuthDate_020987D0 date;
    AuthTime_020987D0 time;
    u8 mac[6];
    u16 essidLen;
    int i;
    u8 *source;
    s32 irq;
    u8 *ap;
    char *essid, *cursor;
    char *out = (char *)fields;
    AuthWiFiInfoWords_020987D0 *info = (AuthWiFiInfoWords_020987D0 *)wifiInfo;
    sub_02007528(out, 0, 0x94);
    if (info->userId != 0) {
        func_arm9_020048EC(out, 14, data_021296FC, info->userId);
    } else {
        func_arm9_020048EC(out, 14, data_021296FC, info->pseudoUserId);
    }
    func_arm9_020048EC(out + 14, 7, data_02129704, info->password);
    if (!*(volatile u8 *)0x27ffe0c) {
        sub_02006FDC();
    }
    func_020075BC((void *)0x27ffe0c, out + 21, 4);
    if (!*(volatile u8 *)0x27ffe10) {
        sub_02006FDC();
    }
    func_020075BC((void *)0x27ffe10, out + 26, 2);
    out[29] = 48;
    sub_02006E00(mac);
    source = mac;
    cursor = out + 31;
    for (i = 0; i < 6; i++, source++, cursor += 2) {
        sub_02004934(cursor, data_0212970C, *source);
    }
    sub_02006D84(owner);
    if ((u8)owner[0] > 6) {
        owner[0] = 1;
    }
    func_arm9_020048EC(out + 44, 3, data_0212970C, (u8)owner[0]);
    func_020075BC(owner + 4, out + 126, 20);
    func_arm9_020048EC(out + 47, 5, data_02129714, (u8)owner[2], (u8)owner[3]);
    if (sub_0200E760(&date) != 0 || sub_0200E6A0(&time) != 0) {
        return 0;
    }
    func_arm9_020048EC(out + 52, 13, data_02129720, date.year, date.month, date.day, time.hour, time.minute, time.second);
    irq = func_02006B84();
    ap = sub_020852CC();
    sub_02005CAC(ap, 6);
    if (!ap) {
        func_02006B98(irq);
        return 0;
    }
    for (i = 0, cursor = out + 65; i < 6; i++, cursor += 2) {
        sub_02004934(cursor, data_0212970C, ap[i]);
    }
    func_arm9_020048EC(out + 111, 14, data_0212973C, sub_02093E40());
    essid = sub_0208525C(&essidLen);
    sub_02005CAC(essid, 32);
    if (!essid) {
        func_02006B98(irq);
        return 0;
    }
    sub_0209697C(essid, out + 114);
    func_020075BC(essid, out + 78, 32);
    func_02006B98(irq);
    return 1;
}