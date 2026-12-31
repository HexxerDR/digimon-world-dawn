#include "types.h"

/* One WEP key slot of the access-point settings. */
typedef struct Wep0222D5B8 {
    u32 ascii;          /* 0x00: not certain; 1 = the key arrives as raw bytes and is stored as hex text */
    u32 index;          /* 0x04 */
    u8 key[0x20];       /* 0x08 */
} Wep0222D5B8;

typedef struct Ap0222D5B8 {
    u8 ssid[0x20];      /* 0x00 */
    u8 pad20[0xC];
    u32 security;       /* 0x2C */
    u32 keyIndex;       /* 0x30 */
    u8 pad34[0x28];
    Wep0222D5B8 wep[4];     /* 0x5C */
    u8 pass[0x48];      /* 0xFC */
    u8 pad144[0x10];
} Ap0222D5B8;

typedef struct Aoss0222D5B8 {
    u8 pad0[0x100];
    Ap0222D5B8 ap;          /* 0x100 */
} Aoss0222D5B8;

/* Connection settings built from the received ones. */
typedef struct Conf0222D5B8 {
    u8 ssid[0x20];      /* 0x00 */
    s32 mode;           /* 0x20 */
    s32 keyIndex;       /* 0x24 */
    u8 key[4][0x20];    /* 0x28 */
    u8 pass[0x40];      /* 0xA8 */
} Conf0222D5B8;

extern Conf0222D5B8 data_022526A8;
extern Aoss0222D5B8 data_02252790;
void sub_0201db78(void *dst, const void *src);
u32 sub_0201db5c(const void *str);
void sub_0201a0e8(void *dst, const void *src, u32 size);
void func_0222D74C(u8 *out, u8 *str, s32 len);

s32 func_ov03_0222D5B8(void)
{
    u8 text[0x21];
    s32 result;
    s32 i;

    result = 1;
    sub_0201db78(data_022526A8.ssid, data_02252790.ap.ssid);
    switch (data_02252790.ap.security) {
    case 0:
        data_022526A8.mode = 0;
        break;
    case 1:
        if (data_02252790.ap.keyIndex == 0) {
            result = -7;
            break;
        }
        data_022526A8.keyIndex = data_02252790.ap.keyIndex;
        for (i = 0; i < 4; i++) {
            u8 *key = text;

            sub_0201a0e8(key, data_02252790.ap.wep[i].key, 0x20);
            key[0x20] = 0;
            switch (sub_0201db5c(key)) {
            case 0:
                break;
            case 5:
                data_022526A8.mode = 1;
                __memcpy(data_022526A8.key[i], key, 5);
                break;
            case 10:
                data_022526A8.mode = 1;
                func_0222D74C(data_022526A8.key[i], key, 10);
                break;
            case 13:
                data_022526A8.mode = 2;
                __memcpy(data_022526A8.key[i], key, 13);
                break;
            case 26:
                data_022526A8.mode = 2;
                func_0222D74C(data_022526A8.key[i], key, 26);
                break;
            case 16:
                data_022526A8.mode = 3;
                __memcpy(data_022526A8.key[i], key, 16);
                break;
            case 32:
                data_022526A8.mode = 3;
                func_0222D74C(data_022526A8.key[i], key, 32);
                break;
            default:
                result = -7;
                break;
            }
        }
        break;
    case 2:
        data_022526A8.mode = 4;
        __memcpy(data_022526A8.pass, data_02252790.ap.pass, 0x40);
        break;
    case 3:
        data_022526A8.mode = 5;
        __memcpy(data_022526A8.pass, data_02252790.ap.pass, 0x40);
        break;
    default:
        result = -7;
        break;
    }
    return result;
}