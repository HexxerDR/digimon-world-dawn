#include "types.h"

typedef struct Net0222E2A8 {
    u32 ssidLen;        /* 0x00 */
    u8 ssid[0x20];      /* 0x04 */
    u8 pad24[4];
    u8 bssid[4];        /* 0x28 */
    u8 pad2C[2];
    u16 privacy;        /* 0x2E */
} Net0222E2A8;

typedef struct NetList0222E2A8 {
    u32 count;
    Net0222E2A8 net[1];
} NetList0222E2A8;

extern const char data_02250360[];

void sub_0201a0e8(void *dst, const void *src, u32 size);
u32 sub_0201db5c(const void *str);
s32 sub_0201a1c0(const void *a, const void *b, u32 size);

s32 func_ov03_0222E2A8(NetList0222E2A8 *now, NetList0222E2A8 *old, u32 *index)
{
    u8 ssid[0x22];
    u8 name[0x22];
    Net0222E2A8 *a;
    Net0222E2A8 *b;
    u32 j;
    s32 found;
    s32 ret;
    s32 inNow;
    s32 inOld;
    u32 n;
    u32 len;
    u32 i;

    found = 0;
    ret = 0;
    a = now->net;
    b = old->net;
    for (i = 0; i < now->count; i++) {
        __clear(ssid, sizeof(ssid));
        sub_0201a0e8(ssid, a->ssid, 0x20);
        ssid[a->ssidLen] = 0;
        /* rs2 draft a: the ROM reads the length only when the list is not empty (bls at fn+0x56, ldr at fn+0x58) */
        j = 0;
        n = old->count;
        if (j < n) {
            len = a->ssidLen;
            do {
                if (len == 0 || len > 0x20) {
                    break;
                }
                if (len == 1 && (a->ssid[0] == 0 || a->ssid[0] == ' ')) {
                    break;
                }
                if (sub_0201a1c0(ssid, b->ssid, sub_0201db5c(ssid)) == 0 && sub_0201a1c0(a->bssid, b->bssid, 4) == 0 &&
                    a->privacy != b->privacy && a->privacy == 0) {
                    found = 1;
                    break;
                }
                b++;
                j++;
            } while (j < n);
        }
        if (found) {
            break;
        }
        a++;
        b = old->net;
    }
    if (!found) {
        __clear(name, sizeof(name));
        inNow = 0;
        inOld = 0;
        a = now->net;
        b = old->net;
        for (j = 0; j < old->count; j++) {
            sub_0201a0e8(name, b->ssid, 0x20);
            name[b->ssidLen] = 0;
            if (sub_0201a1c0(name, data_02250360, sub_0201db5c(data_02250360)) == 0 && b->privacy == 0) {
                inOld = 1;
                break;
            }
            b++;
        }
        for (i = 0; i < now->count; i++) {
            sub_0201a0e8(name, a->ssid, 0x20);
            name[a->ssidLen] = 0;
            if (sub_0201db5c(name) == sub_0201db5c(data_02250360) &&
                sub_0201a1c0(name, data_02250360, sub_0201db5c(data_02250360)) == 0 && a->privacy == 0) {
                inNow = 1;
                break;
            }
            a++;
        }
        if (inNow && !inOld) {
            found = 1;
        }
    }
    if (found) {
        *index = i;
        ret = 1;
    }
    return ret;
}