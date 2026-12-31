#include "types.h"

typedef unsigned long long Tick0222DFBC;

/* a station address, copied as a whole */
typedef struct Bssid0222DFBC {
    u8 octet[6];
} Bssid0222DFBC;

/* one scan result of the wireless library (0xC0 bytes) */
typedef struct BssDesc0222DFBC {
    u16 length;         /* 0x00 */
    u16 rssi;           /* 0x02 */
    Bssid0222DFBC bssid; /* 0x04 */
    u16 ssidLength;     /* 0x0A */
    u8 ssid[0x20];      /* 0x0C */
    u16 capaInfo;       /* 0x2C */
    u8 pad2E[0x92];
} BssDesc0222DFBC;

typedef struct ApEntry0222DFBC {
    s32 ssidLength;     /* 0x00 */
    u8 ssid[0x24];      /* 0x04 */
    Bssid0222DFBC bssid; /* 0x28 */
    u16 hasWep;         /* 0x2E */
} ApEntry0222DFBC;

typedef struct ApList0222DFBC {
    s32 count;
    ApEntry0222DFBC entries[1];
} ApList0222DFBC;

typedef struct Alarm0222DFBC {
    u32 unk[12];
} Alarm0222DFBC;

extern s32 data_02252520;
extern u32 data_02250358;
extern s32 data_022524C0;
extern BssDesc0222DFBC *data_0225250C;
extern s32 data_022524E8;
extern s32 data_022524C8;
extern u8 data_022525C4[];
extern Bssid0222DFBC data_0225253C;

void *func_0222B5A8(s32 a, s32 size);
void func_0222B594(void *p);
u32 func_0222B5D4(void);
s32 func_0222EAE0(s32 a, s32 b, s32 c, s32 d);
s32 func_0222E7A8(void);
s32 func_0222EBEC(BssDesc0222DFBC *buf, s32 max);
s32 func_0222E2A8(ApList0222DFBC *now, ApList0222DFBC *prev, s32 *index);
void func_0222B51C(u8 *dst, u8 *mac);
void func_0222B2BC(void);
void func_0222E760(void *arg);
void func_020069EC(Alarm0222DFBC *alarm);
void func_02006834(Alarm0222DFBC *alarm, Tick0222DFBC tick, void (*handler)(void *), void *arg);
void func_0200679C(Alarm0222DFBC *alarm);
void func_02004B48(u32 ms);
void func_0201A0E8(void *dst, const void *src, u32 size);
void func_0201DB78(u8 *dst, const u8 *src);

s32 func_ov03_0222DFBC(void)
{
    s32 ret = -1;
    s32 retry;
    s32 i;
    s32 count;
    s32 size;
    ApList0222DFBC *list;
    ApList0222DFBC *prev = 0;
    BssDesc0222DFBC *desc;
    s32 index = 0;
    s32 found;
    s32 running;
    s32 msg;
    s32 n;
    ApEntry0222DFBC *entry;
    u8 name[0x20];
    Alarm0222DFBC alarm;

    size = data_02252520 * sizeof(ApEntry0222DFBC) + sizeof(ApList0222DFBC);
    list = func_0222B5A8(1, size);
    if (list == 0) {
        goto end;
    }
    prev = func_0222B5A8(1, size);
    if (prev == 0) {
        goto end;
    }

    for (retry = 0; retry < 30 && data_022524C0 == 0; retry++) {
        if (func_0222B5D4() >= data_02250358) {
            break;
        }
        if (func_0222EAE0(0, 0, 0, 0x30BFFE) == 0) {
            ret = -2;
            goto end;
        }
        func_020069EC(&alarm);
        func_02006834(&alarm, 0xFFB10, func_0222E760, (void *)0x13);
        running = 1;
        found = 0;
        while (running) {
            func_02004B48(10);
            if (func_0222B5D4() >= data_02250358) {
                break;
            }
            if (data_022524C0 != 0) {
                break;
            }
            while ((msg = func_0222E7A8()) != 0) {
                switch (msg) {
                case 4:
                case 8:
                case 18:
                    break;
                case 19:
                    running = 0;
                    break;
                case 5:
                    n = func_0222EBEC(data_0225250C, data_02252520);
                    if (n > found) {
                        found = n;
                        func_0200679C(&alarm);
                        func_02006834(&alarm, 0xFFB10, func_0222E760, (void *)0x13);
                    }
                    break;
                case 10:
                    running = 0;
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
                    running = 0;
                    break;
                }
            }
        }
        func_0200679C(&alarm);
        while (func_0222E7A8() != 0) {
        }
        if (data_022524C0 != 0) {
            break;
        }

        count = 0;
        if (found >= data_02252520) {
            ret = -6;
            goto end;
        }
        for (i = 0, desc = data_0225250C; i < found; i++, desc++) {
            func_0201A0E8(list->entries[count].ssid, desc->ssid, 0x20);
            list->entries[count].ssidLength = desc->ssidLength;
            list->entries[count].ssid[desc->ssidLength] = 0;
            list->entries[count].hasWep = (desc->capaInfo & 0x10) ? 1 : 0;
            __memcpy(&list->entries[count].bssid, &desc->bssid, sizeof(Bssid0222DFBC));
            count++;
        }
        list->count = found;

        if (data_022524E8 != 1 && func_0222E2A8(list, prev, &index) != 0) {
            entry = &list->entries[index];
            data_022524C8 = index;
            func_0201DB78(data_022525C4, entry->ssid);
            __memcpy(&data_0225253C, &entry->bssid, sizeof(Bssid0222DFBC));
            func_0222B51C(name, data_0225253C.octet);
            break;
        }
        func_0201A0E8(prev, list, size);
        data_022524E8 = 2;
        func_0222B2BC();
    }

    if (retry >= 30 || func_0222B5D4() > data_02250358) {
        ret = -3;
    } else if (data_022524C0 != 0) {
        ret = -8;
    } else {
        ret = 1;
    }

end:
    if (list != 0) {
        func_0222B594(list);
    }
    if (prev != 0) {
        func_0222B594(prev);
    }
    return ret;
}