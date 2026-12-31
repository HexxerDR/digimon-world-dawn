#include "types.h"

/* DWCi_ParseServerDate (NitroDWC auth_netcheck.c; hgss template, Dawn's keeps only the offset) */
typedef long long s64_0209B2DC;

typedef struct RTCDate_0209B2DC {
    u32 year, month, day, week;
} RTCDate_0209B2DC;

typedef struct RTCTime_0209B2DC {
    u32 hour, minute, second;
} RTCTime_0209B2DC;

int sub_0201db5c(const char *p);
s32 sub_0200e760(RTCDate_0209B2DC *p);
s32 sub_0200e6a0(RTCTime_0209B2DC *p);
s64_0209B2DC sub_0200e9e0(RTCDate_0209B2DC *a, RTCTime_0209B2DC *b);
char *sub_0201db78(char *a, const char *b);
long sub_0201fb80(const char *p);
int func_0201DCC0(const char *a, const char *b);
extern char data_02129BE8[];
extern int data_02134960;
extern char *data_02129BB8[];
extern s64_0209B2DC data_021F50A4;
extern int data_021F50A0;

int func_arm9_0209B2DC(char *s)
{
    RTCDate_0209B2DC date;
    RTCTime_0209B2DC time;
    char buf[32];
    s64_0209B2DC now, then;
    int i;
    int n = sub_0201db5c(s);
    if (n != (int)sub_0201db5c(data_02129BE8) || s[7] != 32 || s[11] != 32 || s[16] != 32 || s[19] != 58 || s[22] != 58 || s[25] != 32) {
        goto fail;
    }
    if (sub_0200e760(&date) != 0 || sub_0200e6a0(&time) != 0) {
        goto fail;
    }
    now = sub_0200e9e0(&date, &time);
    if (now == -1) {
        goto fail;
    }
    sub_0201db78(buf, s);
    buf[7] = 0;
    buf[11] = 0;
    buf[16] = 0;
    buf[19] = 0;
    buf[22] = 0;
    buf[25] = 0;
    data_02134960 = 0;
    date.year = sub_0201fb80(buf + 12);
    if (data_02134960 == 34) {
        goto fail;
    }
    date.year -= 2000;
    date.month = 13;
    for (i = 0; i < 12; i++) {
        if (!func_0201DCC0(data_02129BB8[i], buf + 8)) {
            date.month = i + 1;
            break;
        }
    }
    if (date.month > 12) {
        goto fail;
    }
    data_02134960 = 0;
    date.day = sub_0201fb80(buf + 5);
    if (data_02134960 == 34) {
        goto fail;
    }
    data_02134960 = 0;
    time.hour = sub_0201fb80(buf + 17);
    if (data_02134960 == 34) {
        goto fail;
    }
    data_02134960 = 0;
    time.minute = sub_0201fb80(buf + 20);
    if (data_02134960 == 34) {
        goto fail;
    }
    data_02134960 = 0;
    time.second = sub_0201fb80(buf + 23);
    if (data_02134960 == 34) {
        goto fail;
    }
    then = sub_0200e9e0(&date, &time);
    if (then == -1) {
        goto fail;
    }
    data_021F50A4 = now - then;
    data_021F50A0 = 1;
    return 1;
fail:
    return 0;
}