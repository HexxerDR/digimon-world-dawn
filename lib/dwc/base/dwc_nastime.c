/* dwc_nastime of the DWC library (NitroDWC): reads the "Date" line of the authentication server's answer and keeps how far the clock
 * of the console is from it.
 * Our own C; names of the file and the function after pokebw2, lib/dwc/src/base/dwc_nastime.c, names of the two variables from ntrtwl,
 * NitroDWC/libraries/base/src/dwc_nasfunc.c. */
#include <nitro.h>
#include <stdlib.h>
#include <string.h>
#include <auth/dwc_nastime.h>

/* the headers of ntrtwl have no errno.h */
extern int errno;
#define ERANGE 34

/* order and values of pokebw2: they stand before the names of the months, and the compiler sorts all of them together */
s64 DWCnastimediff = 0;
BOOL DWCnastimediffvalid = FALSE;

static const char * month_names[12] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };

BOOL DWC_Auth_SetNasTimeDiff (const char * dateHeader)
{
    RTCDate date;
    RTCTime time;
    char buf[32];
    s64 now, then;
    int i;
    int len = strlen(dateHeader);

    if (len != (int)strlen("Fri, 03 Mar 2006 01:28:13 GMT") || dateHeader[7] != ' ' || dateHeader[11] != ' ' || dateHeader[16] != ' ' || dateHeader[19] != ':' || dateHeader[22] != ':' || dateHeader[25] != ' ') {
        goto fail;
    }
    if (RTC_GetDate(&date) != RTC_RESULT_SUCCESS || RTC_GetTime(&time) != RTC_RESULT_SUCCESS) {
        goto fail;
    }
    now = RTC_ConvertDateTimeToSecond(&date, &time);
    if (now == -1) {
        goto fail;
    }
    strcpy(buf, dateHeader);
    buf[7] = 0;
    buf[11] = 0;
    buf[16] = 0;
    buf[19] = 0;
    buf[22] = 0;
    buf[25] = 0;
    errno = 0;
    date.year = atol(buf + 12);
    if (errno == ERANGE) {
        goto fail;
    }
    date.year -= 2000;
    date.month = 13;
    for (i = 0; i < 12; i++) {
        if (!strcmp(month_names[i], buf + 8)) {
            date.month = i + 1;
            break;
        }
    }
    if (date.month > 12) {
        goto fail;
    }
    errno = 0;
    date.day = atol(buf + 5);
    if (errno == ERANGE) {
        goto fail;
    }
    errno = 0;
    time.hour = atol(buf + 17);
    if (errno == ERANGE) {
        goto fail;
    }
    errno = 0;
    time.minute = atol(buf + 20);
    if (errno == ERANGE) {
        goto fail;
    }
    errno = 0;
    time.second = atol(buf + 23);
    if (errno == ERANGE) {
        goto fail;
    }
    then = RTC_ConvertDateTimeToSecond(&date, &time);
    if (then == -1) {
        goto fail;
    }
    DWCnastimediff = now - then;
    DWCnastimediffvalid = TRUE;
    return TRUE;

fail:
    return FALSE;
}
