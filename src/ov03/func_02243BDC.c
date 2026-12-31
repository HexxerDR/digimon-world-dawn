#include "types.h"

/* renewInfo (DWC utility search.c; pokebw2 template) */
typedef struct ApEntry_02243BDC {
    u8 ssid[32];     /* 0x00 */
    u8 bssid[6];     /* 0x20 */
    u16 linkLevel;   /* 0x26 */
    u8 security;     /* 0x28 */
} ApEntry_02243BDC;

typedef struct ApScan_02243BDC {
    u8 pad_0000[0xf00];
    u8 scanBuffer[0x400];         /* 0x0f00 */
    ApEntry_02243BDC entries[20]; /* 0x1300 */
} ApScan_02243BDC;

typedef struct BssDesc_02243BDC {
    u8 pad_00[4];
    u8 bssid[6];          /* 0x04 */
    u8 pad_0a[2];
    u8 ssid[32];          /* 0x0c */
    u16 capaInfo;         /* 0x2c */
    u8 pad_2e[0x3c - 0x2e];
    u16 gameInfoLength;   /* 0x3c */
} BssDesc_02243BDC;

typedef struct ScanCb_02243BDC {
    u8 pad_00[0xe];
    u16 bssDescCount;               /* 0x0e */
    BssDesc_02243BDC *bssDesc[16];  /* 0x10 */
    u16 linkLevel[16];              /* 0x50 */
} ScanCb_02243BDC;

typedef struct OtherElement_02243BDC {
    u8 id;
    u8 length;
    u8 *data;
} OtherElement_02243BDC;

typedef struct OtherElements_02243BDC {
    u8 count;
    OtherElement_02243BDC element[16];
} OtherElements_02243BDC;

void sub_02005cac(void *, u32);
s32 sub_0201a1c0(const void *, const void *, u32);
void sub_020075bc(const void *, void *, u32);
OtherElements_02243BDC sub_02010d64(BssDesc_02243BDC *desc);

extern ApScan_02243BDC *data_02253B4C;
extern u8 data_022500B8[];
extern u8 data_022500B4[];

void func_ov03_02243BDC(const ScanCb_02243BDC *cb)
{
    ApEntry_02243BDC *list = data_02253B4C->entries;
    OtherElements_02243BDC elements;
    BssDesc_02243BDC *desc;
    ApEntry_02243BDC *entry;
    int i;
    int j;
    int k;
    int count;

    sub_02005cac(data_02253B4C->scanBuffer, sizeof(data_02253B4C->scanBuffer));
    for (i = 0; i < cb->bssDescCount; i++) {
        desc = cb->bssDesc[i];
        if (desc->ssid[0] == 0 || desc->gameInfoLength != 0) {
            continue;
        }
        for (j = 0; j < 20; j++) {
            if (sub_0201a1c0(desc->bssid, list[j].bssid, 6) == 0) {
                break;
            }
        }
        if (j == 20) {
            for (j = 0; j < 20; j++) {
                if (sub_0201a1c0(list[j].bssid, data_022500B8, 6) == 0) {
                    break;
                }
            }
            if (j == 20) {
                return;
            }
        }
        entry = &list[j];
        sub_020075bc(desc->bssid, entry->bssid, 6);
        sub_020075bc(desc->ssid, entry->ssid, 32);
        entry->linkLevel = cb->linkLevel[i];
        if (!(desc->capaInfo & 0x10)) {
            entry->security = 0;
        } else {
            entry->security = 1;
            elements = sub_02010d64(desc);
            count = elements.count;
            for (k = 0; k < count; k++) {
                if (elements.element[k].id == 0x30) {
                    entry->security = 2;
                    break;
                }
                if (elements.element[k].id == 0xdd && elements.element[k].length >= 4 &&
                    sub_0201a1c0(elements.element[k].data, data_022500B4, 4) == 0) {
                    entry->security = 2;
                    break;
                }
            }
        }
    }
}