#include "types.h"

/* One WEP key slot of the access-point settings. */
typedef struct Wep0222D81C {
    u32 ascii;          /* 0x00: not certain; 1 = the key arrives as raw bytes and is stored as hex text */
    u32 index;          /* 0x04 */
    u8 key[0x20];       /* 0x08 */
} Wep0222D81C;

typedef struct Ap0222D81C {
    u8 ssid[0x20];      /* 0x00 */
    u8 pad20[0xC];
    u32 security;       /* 0x2C */
    u32 keyIndex;       /* 0x30 */
    u8 pad34[0x28];
    Wep0222D81C wep[4];     /* 0x5C */
    u8 pass[0x48];      /* 0xFC */
    u8 pad144[0x10];
} Ap0222D81C;

typedef struct Aoss0222D81C {
    u8 pad0[0x100];
    Ap0222D81C ap;          /* 0x100 */
} Aoss0222D81C;

extern Aoss0222D81C data_02252790;
#define SWAP16(x) ((u16)((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00)))

u8 *func_0222DE88(u8 **cur, u8 *end, u32 *type, s32 *len);
s32 func_0222B558(u8 *dst, s8 v);
void sub_0201a0e8(void *dst, const void *src, u32 size);
void sub_0201a154(void *dst, s32 value, u32 size);

s32 func_ov03_0222D81C(u8 *msg)
{
    u8 *cur;
    u32 type;
    s32 len;
    u8 *end;
    s32 found;
    u8 *data;
    u8 *key;
    s32 i;
    u16 value;

    cur = msg + 8;
    found = 0;
    end = cur + SWAP16(*(u16 *)msg);
    while ((data = func_0222DE88(&cur, end, &type, &len)) != 0) {
        switch (type) {
        case 0x201:
            __clear(data_02252790.ap.ssid, sizeof(data_02252790.ap.ssid));
            sub_0201a0e8(data_02252790.ap.ssid, data, len);
            found = 1;
            break;
        case 0x202:
            data_02252790.ap.security = SWAP16(*(u16 *)data);
            break;
        case 0x203:
            value = SWAP16(*(u16 *)data);
            for (i = 0; i < 4; i++) {
                data_02252790.ap.wep[i].ascii = value;
            }
            break;
        case 0x204:
            value = SWAP16(*(u16 *)data);
            for (i = 0; i < 4; i++) {
                data_02252790.ap.wep[i].index = value;
            }
            break;
        case 0x205:
            data_02252790.ap.keyIndex = SWAP16(*(u16 *)data);
            break;
        case 0x206:
        case 0x207:
        case 0x208:
        case 0x209:
            sub_0201a154(data_02252790.ap.wep[type - 0x206].key, 0, sizeof(data_02252790.ap.wep[0].key));
            if (data_02252790.ap.wep[0].ascii == 1) {
                key = data_02252790.ap.wep[type - 0x206].key;
                for (i = 0; i < len; i++) {
                    key += func_0222B558(key, *(s8 *)data++);
                }
            } else {
                sub_0201a0e8(data_02252790.ap.wep[type - 0x206].key, data, len);
            }
            break;
        case 0x20a:
            __clear(data_02252790.ap.pass, sizeof(data_02252790.ap.pass));
            sub_0201a0e8(data_02252790.ap.pass, data, len);
            break;
        }
    }
    return found;
}