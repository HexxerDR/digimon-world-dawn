#include "types.h"

/* Wi-Fi setup utility (Thumb): AP scan. Allocates a 0x3000 scan buffer, starts the scan (0x0222AD2C), waits for
   scan messages with an 8 s alarm, then converts the found BSS descriptors (0xC0 each) into a newly allocated
   list of 0x54-byte entries stored at *out. Returns 0 on success, -1 otherwise. Sibling of func_ov03_0222A430. */
typedef struct {
    u8 b[0x2c];
} OSAlarm;

typedef struct {
    u8 b[0x54];
} ApEntry;

typedef struct {
    s32 count;
    ApEntry e[1];
} ApList;

extern void *(*data_022522EC)(u32);
extern void (*data_022522F8)(void *);
extern u8 data_0225230C[];

s32 func_ov03_0222AD2C(void *bssid, void *ssid, s32 len, s32 c);
s32 func_ov03_0222ACE8(void);
s32 func_ov03_0222AE40(void *buf, s32 max);
s32 func_ov03_0222A9F8(void *in, ApEntry *out);
void func_020069EC(OSAlarm *);
void func_02006834(OSAlarm *, unsigned long long, void (*)(void *), void *);
void func_0200679C(OSAlarm *);
s32 func_020058A0(void *, s32 *, s32);
void func_ov03_0222A98C(void *);

s32 func_ov03_0222A614(ApList **out)
{
    s32 result;
    s32 loop;
    u8 *buf;
    s32 msg;
    OSAlarm alarm;
    s32 count;
    s32 found;
    s32 retries;
    u8 *p;
    ApList *list;
    s32 i;

    found = 0;
    result = -1;
    loop = 1;
    count = 0;
    retries = 0;
    if (data_022522EC == NULL || data_022522F8 == NULL) {
        return -1;
    }
    p = data_022522EC(0x3000);
    if (p == NULL) {
        return -1;
    }
    buf = p;
    if (func_ov03_0222AD2C(NULL, NULL, 0, 0x30bffe) != 0) {
    func_020069EC(&alarm);
    func_02006834(&alarm, 0x3fec42, func_ov03_0222A98C, (void *)0x13);
    do {
        func_020058A0(data_0225230C, &msg, 1);
        switch (msg) {
        case 19:
            if (found == 0) {
                if (retries != 0) {
                    count = func_ov03_0222AE40(p, 0x40);
                }
                if (func_ov03_0222ACE8() == 0) {
                    goto cleanup;
                }
                found = 1;
            }
            break;
        case 5:
            if (found == 0) {
                if (retries < 8) {
                    retries++;
                } else {
                    count = func_ov03_0222AE40(p, 0x40);
                    if (func_ov03_0222ACE8() == 0) {
                        goto cleanup;
                    }
                    found = 1;
                }
            }
            break;
        case 10:
            loop = 0;
            result = 0;
            break;
        case 4:
        case 8:
        case 18:
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 6:
        case 7:
        case 9:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        default:
            goto cleanup;
        }
    } while (loop);
    if (count != 0) {
        list = data_022522EC(sizeof(ApList) + sizeof(ApEntry) * (count - 1));
        if (list == NULL) {
            goto cleanup;
        }
    } else {
        list = data_022522EC(sizeof(ApList));
        if (list == NULL) {
            goto cleanup;
        }
    }
    *out = list;
    list->count = count;
    for (i = 0; i < count; i++) {
        func_ov03_0222A9F8(p, &list->e[i]);
        p += 0xC0;
    }
cleanup:
    func_0200679C(&alarm);
    while (func_020058A0(data_0225230C, &msg, 0) == 1) {
    }
    }
    data_022522F8(buf);
    return result;
}
