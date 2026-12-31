/* ov03_02227e20: the AOSS client (aoss.c of Nintendo's DWC utility), Buffalo's one-touch setup. It looks for the access point named
 * ESSID-AOSS, joins it with a fixed WEP key and talks to it in UDP packets on port 22416 in three stages: hello, security settings, end.
 * The packets are encrypted with RC4 under the id of the access point; the result are the keys of the network.
 * Our own C. File border, names in the comments and struct fields from pokebw2, lib/dwcutil/src/aoss.c (a newer version).
 * THUMB code. Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "ov03_util.h"

#define AOSS_SSID "ESSID-AOSS"
#define AOSS_KEY "MELCO"
#define AOSS_PORT 22416
#define AOSS_CLIENT_ADDR 0xc0a80b65 /* 192.168.11.101 */
#define AOSS_ROUTER_ADDR 0xc0a80b01 /* 192.168.11.1 */
#define AOSS_PACKET_SIZE 0x5dc
#define AOSS_PROTOCOL 0x11
#define AOSS_TO_ALL 0xff

/* stages; a stage number is also the state of the main loop */
enum { STAGE_HELLO, STAGE_SECURITY, STAGE_END };
#define STATE_DONE 100

/* what checkAP says of a scan */
enum { SCAN_ONE = 0, SCAN_SEVERAL = 4, SCAN_NONE = 5 };

/* kinds of security, as bits */
enum { TYPE_WEP40 = 1, TYPE_WEP104 = 2, TYPE_TKIP = 4, TYPE_AES = 8 };

/* records of a message */
enum {
    RECORD_HELLO = 1,
    RECORD_SECURITY = 2,
    RECORD_WEP40 = 3,
    RECORD_WEP104 = 4,
    RECORD_TKIP = 5,
    RECORD_AES = 6,
    RECORD_STATUS = 7,
    RECORD_BSSID = 10
};

/* numbers of more than one byte in a message are big endian */
typedef struct {
    u8 type;
    u8 reserved;
    u16 length;
    u16 next; /* from the first item, 0 = last */
    u8 data[1]; /* 0x06 */
} Item;

typedef struct {
    u8 type;
    u8 reserved;
    u16 length;
    union {
        s32 status;
        Item items[1];
        struct {
            u16 flags;
            Item items[1]; /* 0x06 */
        } secure;
    } payload;
} Record;

typedef struct {
    u16 version;
    u16 unk02;
    u16 unk04;
    u16 command; /* 0x06 */
    u16 type;
    u16 size; /* 0x0a: of the body */
    u16 cryptType; /* 0x0c */
    s8 checksum; /* 0x0e */
    u8 protocol;
    u8 id[8]; /* 0x10: 6 bytes of address, 2 of a number */
} Header;

/* the body of an encrypted message */
typedef struct {
    u16 size;
    u8 iv[2];
    u8 data[1];
} CryptBody;

typedef struct {
    s32 sock;
    s32 length;
    s32 unk08;
    u8 data[0x5ec];
} Packet;

typedef struct {
    u8 name[0x80];
    u8 info[0x80];
    u8 extra[4];
} Hello;

typedef struct {
    u32 enable;
    u32 keyLength; /* 0x04 */
    char ssid[0x28]; /* 0x08 */
    u8 keys[4][0x40]; /* 0x30 */
} WepSettings;

typedef struct {
    u32 enable;
    u32 keyLength;
    char ssid[0x28];
    u8 key[0x40];
} WpaSettings;

typedef struct {
    u32 renew;
    u32 encryptLevel;
    WepSettings wep40; /* 0x008 */
    WepSettings wep104; /* 0x138 */
    WpaSettings tkip; /* 0x268 */
    WpaSettings aes; /* 0x2d8 */
    u32 bssid[2];
} Settings;

typedef struct {
    u8 wep40Key[4][6];
    u8 wep40Ssid[33]; /* 0x18 */
    u8 wep104Key[4][14]; /* 0x39 */
    u8 wep104Ssid[33]; /* 0x71 */
    u8 tkipKey[64]; /* 0x92 */
    u8 tkipSsid[33]; /* 0xd2 */
    u8 aesKey[64]; /* 0xf3 */
    u8 aesSsid[33]; /* 0x133 */
} Keys;

typedef struct {
    u8 dataType;
    u16 dataLength;
    u8 productName[0x100];
} Product;

/* the caller's request, with room for the answer; -1 in a count or an interval means the default */
typedef struct {
    u16 supportSecurity;
    Product product; /* 0x002 */
    s16 scanCount; /* 0x106 */
    s16 scanInterval;
    s16 sendCount; /* 0x10a */
    s16 sendInterval;
    s16 selectTimeout; /* 0x10e: in milliseconds */
    u8 macAddress[6]; /* 0x110 */
    u8 result; /* 0x116 */
    Keys keys; /* 0x117 */
} AossInfo;

typedef struct {
    const u8 *data;
    s32 length; /* 0x04 */
    u32 wanted; /* 0x08: TYPE_ bits */
    u32 found; /* 0x0c */
    u32 addr; /* 0x10: of the access point */
    u32 netmask; /* 0x14 */
    s8 reconnected; /* 0x18 */
    s8 version; /* 0x19 */
} Request;

typedef struct {
    s16 count;
    s16 time;
} Retry;

typedef struct {
    u32 router;
    u32 unk04[3];
    u32 client;
} Endpoints;

typedef struct {
    s32 sec;
    s32 usec;
} TimeVal;

typedef struct {
    s32 hour;
    s32 minute;
    s32 second;
} RtcTime;

typedef struct {
    u32 state;
    u32 mul;
    u32 add;
} Random;

typedef struct {
    u32 i;
    u32 j;
    u8 *s;
    u32 n;
} Rc4;

typedef struct {
    u8 iv[2];
    u8 key[0x62];
} CipherKey;

s32 sub_0200e6a0(RtcTime *time); /* RTC_GetTime */

void func_ov03_02227E20(s32 sock, Ov03PollFd *fd);
void func_ov03_02227E28(Ov03PollFd *fd);
u16 func_ov03_02227E34(void);
s32 func_ov03_02227EB0(const char *text);
u16 func_ov03_02227EC4(u16 value);
u32 func_ov03_02227EDC(u32 value);
u16 func_ov03_02227F14(u16 value);
u32 func_ov03_02227F2C(u32 value);
s32 func_ov03_02227F64(s32 sock);
s32 func_ov03_02227F6C(s32 sock, Ov03SockAddr *addr, u8 length);
s32 func_ov03_02227F78(s32 domain, s32 type, s32 protocol);
s32 func_ov03_02227F80(s32 sock, s32 level, s32 name, const void *value, s32 length);
s32 func_ov03_02227F84(s32 sock, const void *buffer, s32 size, s32 flags, Ov03SockAddr *to, s32 toLength);
s32 func_ov03_02227F9C(s32 count, Ov03PollFd *readFds, void *writeFds, void *exceptFds, TimeVal *timeout);
s32 func_ov03_02227FE8(s32 sock, void *buffer, s32 size, s32 flags, Ov03SockAddr *from, s32 *fromLength);
void func_ov03_02228004(void *dst, s32 value, u32 size);
void func_ov03_02228010(void *dst, const void *src, u32 size);
s32 func_ov03_02228020(const u8 *a, const u8 *b, s32 size);
s32 func_ov03_02228048(void);
s32 func_ov03_02228074(u32 addr, u32 netmask, u32 router);
void func_ov03_022280D8(u32 name, void *p, s32 size);
void *func_ov03_022280F0(u32 name, s32 size);
void func_ov03_02228114(u8 *block, s32 length, u8 *work);
void func_ov03_02228150(const char *mask, u8 *block, s32 length);
void func_ov03_0222817C(s32 round, char *out, s32 length, const char *key, s32 keyLength);
s32 func_ov03_022281C8(u8 *block, s32 length, const char *key, s32 keyLength);
void func_ov03_02228254(s32 ready, u32 *table);
u32 func_ov03_02228290(u32 crc, const u8 *data, s32 length, s32 ready, u32 *table);
u8 func_ov03_022282D0(const u8 *data, s32 length);
u32 func_ov03_022282FC(Rc4 *rc4);
void func_ov03_02228344(Rc4 *rc4, u8 *out, const u8 *in, u32 length);
void func_ov03_02228374(Rc4 *rc4, const u8 *key, u32 keyLength, u32 n);
s32 func_ov03_022283E0(const u8 *in, u8 *out, u32 length, u8 checksum, const u8 *iv, const u8 *key, u32 keyLength);
s32 func_ov03_02228474(const u8 *in, u8 *out, u32 length, u8 *checksum, u8 *iv, const u8 *key, u32 keyLength);
s32 func_ov03_022284F8(const void *buffer, s32 length, s32 toAll, s32 sock);
void func_ov03_02228560(Header *header, s32 command, s32 length, s32 flags, s8 checksum, s8 protocol, const u8 *id);
void func_ov03_022285C0(s32 encrypt, u8 *dst, const u8 *src, s16 *length, s16 *flags, s8 *checksum);
s16 func_ov03_0222861C(u8 *buffer);
s32 func_ov03_022286A8(const Endpoints *endpoints, const u8 *ids, s32 sock);
s32 func_ov03_02228718(const Endpoints *endpoints, const u8 *ids, s32 sock);
s32 func_ov03_0222880C(const Endpoints *endpoints, const u8 *ids, s32 sock);
s32 func_ov03_02228964(s32 stage, const Endpoints *endpoints, const u8 *ids, s32 sock);
s32 func_ov03_022289C8(s32 flags);
s32 func_ov03_022289D8(s32 slot, const u8 *data, s32 length, Settings *settings, u8 (*session)[0x80]);
s32 func_ov03_02228AFC(const Record *record, u8 *key);
s32 func_ov03_02228B40(const Record *record, WpaSettings *settings);
s32 func_ov03_02228C10(const Record *record, WepSettings *settings);
u32 func_ov03_02228D74(const u8 *data, s32 length);
s32 func_ov03_02228D98(const Item *items, Hello *hello);
s32 func_ov03_02228E70(const u8 *expected, u8 *received);
s32 func_ov03_02228EC4(s32 command, const u8 *id);
s32 func_ov03_02228F0C(u8 *data);
s32 func_ov03_0222901C(s32 state, Packet *packet, s32 *errors, const u8 *ids);
s32 func_ov03_022290E0(s32 state, Packet *packet, s32 *errors, const u8 *ids);
s32 func_ov03_022291E8(s32 state, Packet *packet, s32 *errors, const u8 *ids);
s32 func_ov03_022292F8(s32 state, Packet *packet, s32 *errors, const u8 *ids, s32 sock);
s32 func_ov03_022293B4(s32 mode);
void func_ov03_022293EC(s32 count, u8 *ids, const u8 *mac);
s32 func_ov03_02229424(Ov03AossTarget *target);
s32 func_ov03_02229470(const Ov03AossApList *list);
s32 func_ov03_022294F8(const u8 *text, s32 length);
s32 func_ov03_0222951C(AossInfo *info);
s32 func_ov03_0222972C(void);
void func_ov03_02229738(s32 error);
void func_ov03_02229744(AossInfo *info);
void func_ov03_02229798(void);
u32 func_ov03_022297D0(u32 addr, u32 netmask);
s32 func_ov03_022297F0(AossInfo *info);
void func_ov03_0222A3E4(void *p);
void *func_ov03_0222A3F8(u32 size);

/* In the order of the public version, which gives the ROM's layout (the compiler sorts by size and mixes equal sizes) */
Retry data_022502A8 = { -1, -1 }; /* sDefaultRetry */
u8 data_022502A0[3] = { 9, 8, 0 }; /* sRecordType: the record of each slot of settings */
s32 data_022502A4 = -1; /* the socket */
s32 data_022502AC = -1; /* the mode last told to aosslink.c */
Ov03SocConfig data_022502B0 = { 0, 0x100, func_ov03_022280F0, func_ov03_022280D8, 0, 0, 0, 0, 0, 0, 0x1000, 0x1000 }; /* sSocConfig */

CipherKey data_02251568; /* sCipherKey */
u8 data_02251538[8]; /* sPeerMac: the id of the access point */
Settings data_02251C4C[2]; /* sApInfo */
u32 data_0225184C[256]; /* sCrcTable */
u8 data_022515CC[5][0x80]; /* sSession: the hello in the first ones, then the BSSIDs */
s32 data_02251520; /* encrypt the packets */
Ov03AossApList *data_02251524; /* the scan */
s32 data_02251528; /* the random numbers have their seed */
Ov03AossLink *data_0225152C;
s32 data_02251530; /* the error */
Packet *data_02251534;
Random data_02251540;
Request data_0225154C;

/* 0x0222A3F8 AOSS_MALLOC */
void *func_ov03_0222A3F8(u32 size)
{
    return data_022522EC(size);
}

/* 0x0222A3E4 AOSS_FREE */
void func_ov03_0222A3E4(void *p)
{
    data_022522F8(p);
}

static inline s32 CheckInfo(AossInfo *info)
{
    if (info->scanCount == 0 || info->scanCount < -1 || info->scanInterval < -1 || info->sendCount == 0 || info->sendCount < -1 ||
        info->sendInterval < -1 || info->selectTimeout < -1 || info->product.dataLength == 0 || info->product.dataLength > 0x100 ||
        info->product.productName[info->product.dataLength - 1] != 0) {
        return -1;
    }
    return 0;
}

/* 0x0222A2DC AOSSi_Init: runs the setup; 0 = done, -1 = failed, the reason stands in info->result */
s32 func_ov03_0222A2DC(AossInfo *info)
{
    s32 valid;
    s32 result;

    valid = CheckInfo(info);
    if (data_022522EC == NULL || data_022522F8 == NULL) {
        valid = -1;
    }
    if (valid == -1) {
        info->result = 15;
        func_ov03_02229798();
        return -1;
    }
    data_02251534 = func_ov03_0222A3F8(sizeof(Packet));
    if (data_02251534 == NULL) {
        info->result = 15;
        func_ov03_02229798();
        return -1;
    }
    func_ov03_022293B4(-1);
    result = func_ov03_022297F0(info);
    func_ov03_0222A3E4(data_02251534);
    func_ov03_02229798();
    if (data_022502A4 != -1) {
        func_ov03_02227F64(data_022502A4);
    }
    return result;
}

#define FAIL(code)            \
    do {                      \
        info->result = (code); \
        func_ov03_02229798(); \
        return -1;            \
    } while (0)

/* 0x022297F0 AOSS_Init_old: the whole talk with the access point */
s32 func_ov03_022297F0(AossInfo *info)
{
    Retry scan = data_022502A8;
    Retry send = { 0, 0 };
    s16 timeout;
    s32 r;
    s32 option = 1;
    s32 errors;
    s32 state = STAGE_HELLO;
    s32 newState;
    s32 result;
    Ov03SockAddr from;
    s32 fromLength;
    Ov03PollFd fds;
    TimeVal tv;
    s16 i;
    u8 ids[3][8];
    s32 scanResult;
    Ov03AossTarget target;
    Ov03SockAddr addr;
    u32 ip;
    Endpoints endpoints;
    Packet *packet;

    errors = 0;
    ip = 0;
    func_ov03_02228004(ids, 0, sizeof(ids));
    scan.count = info->scanCount;
    if (scan.count == -1) {
        scan.count = 10;
    }
    send.count = info->sendCount;
    if (send.count == -1) {
        send.count = 10;
    }
    scan.time = info->scanInterval;
    if (scan.time == -1) {
        scan.time = 100;
    }
    send.time = info->sendInterval;
    if (send.time == -1) {
        send.time = 100;
    }
    timeout = info->selectTimeout;
    if (timeout == -1) {
        timeout = 2000;
    }
    func_ov03_02229744(info);
    if ((data_0225154C.wanted & TYPE_WEP40) != TYPE_WEP40) {
        func_ov03_02229738(0x13);
        FAIL(15);
    }
    i = 0;
    func_ov03_022293B4(0);
    for (;;) {
        if (data_02251524 != NULL) {
            func_ov03_0222A3E4(data_02251524);
            data_02251524 = NULL;
        }
        if (func_ov03_0222A614(&data_02251524) == -1) {
            FAIL(15);
        }
        r = func_ov03_02229470(data_02251524);
        if (r == SCAN_SEVERAL) {
            FAIL(2);
        }
        if (r == SCAN_ONE) {
            break;
        }
        if (i >= scan.count) {
            FAIL(1);
        }
        func_ov03_0222A428(scan.time);
        i++;
    }
    func_ov03_022293B4(1);
    func_ov03_02228004(&target, 0, sizeof(target));
    if (func_ov03_02229424(&target) != 0) {
        FAIL(15);
    }
    data_0225152C = func_ov03_0222A3F8(sizeof(Ov03AossLink));
    if (data_0225152C == NULL) {
        FAIL(15);
    }
    func_ov03_02228004(data_0225152C, 0, sizeof(Ov03AossLink));
    for (i = 0; i < scan.count; i++) {
        r = func_ov03_0222A430(&target, data_0225152C);
        if (r == -1) {
            FAIL(15);
        }
        if (r == 0) {
            if (r != 0 || data_0225152C->connected == 1) {
                break;
            }
        }
        func_ov03_0222A428(scan.time);
    }
    if (i == scan.count) {
        FAIL(15);
    }
    if (func_ov03_02228074(AOSS_CLIENT_ADDR, 0xffffff00, AOSS_CLIENT_ADDR) != 0) {
        func_ov03_02229738(0xc);
        FAIL(15);
    }
    func_ov03_02229798();
    func_ov03_022293EC(3, ids[0], info->macAddress);
    data_022502A4 = func_ov03_02227F78(2, 2, 0);
    if (data_022502A4 < 0) {
        FAIL(15);
    }
    if (func_ov03_02227F80(data_022502A4, 0xffff, 1, &option, 4) < 0) {
        func_ov03_02229738(0xb);
        FAIL(15);
    }
    func_ov03_02228004(&addr, 0, sizeof(addr));
    addr.family = 2;
    addr.addr = func_ov03_02227F2C(AOSS_CLIENT_ADDR);
    addr.port = func_ov03_02227F14(AOSS_PORT);
    if (func_ov03_02227F6C(data_022502A4, &addr, 8) < 0) {
        FAIL(15);
    }
    for (;;) {
        packet = data_02251534;
        func_ov03_02228004(&endpoints, 0, sizeof(endpoints));
        endpoints.client = AOSS_CLIENT_ADDR;
        endpoints.router = AOSS_ROUTER_ADDR;
        for (;;) {
            if (state == STAGE_SECURITY && data_0225154C.reconnected != 1) {
                /* once more with an address of the subnet that the hello named */
                if (data_022502A4 != -1) {
                    func_ov03_02227F64(data_022502A4);
                }
                data_022502A4 = -1;
                if (func_ov03_02228048() != 0) {
                    FAIL(15);
                }
                data_02251524 = func_ov03_0222A3F8(sizeof(Ov03AossApList));
                if (data_02251524 == NULL) {
                    FAIL(15);
                }
                for (;;) {
                    if (data_02251524 != NULL) {
                        func_ov03_0222A3E4(data_02251524);
                        data_02251524 = NULL;
                    }
                    scanResult = func_ov03_0222A614(&data_02251524);
                    if (scanResult == -1) {
                        FAIL(15);
                    }
                    r = func_ov03_02229470(data_02251524);
                    if (r == SCAN_SEVERAL) {
                        FAIL(2);
                    }
                    if (r == SCAN_ONE) {
                        break;
                    }
                    if (i >= scan.count) {
                        FAIL(1);
                    }
                    func_ov03_0222A428(scan.time);
                    i++;
                }
                if (scanResult == -1) {
                    FAIL(15);
                }
                data_0225152C = func_ov03_0222A3F8(sizeof(Ov03AossLink));
                if (data_0225152C == NULL) {
                    FAIL(15);
                }
                func_ov03_02228004(data_0225152C, 0, sizeof(Ov03AossLink));
                for (i = 0; i < scan.count; i++) {
                    r = func_ov03_0222A430(&target, data_0225152C);
                    if (r == -1) {
                        FAIL(15);
                    }
                    if (r == 0) {
                        if (r != 0 || data_0225152C->connected == 1) {
                            break;
                        }
                    }
                    func_ov03_0222A428(scan.time);
                }
                if (i == scan.count) {
                    FAIL(15);
                }
                ip = func_ov03_022297D0(data_0225154C.addr, data_0225154C.netmask);
                if (func_ov03_02228074(ip, data_0225154C.netmask, ip) != 0) {
                    func_ov03_02229738(0xc);
                    FAIL(15);
                }
                data_0225154C.reconnected = 1;
                func_ov03_02229798();
                data_022502A4 = func_ov03_02227F78(2, 2, 0);
                if (data_022502A4 < 0) {
                    FAIL(15);
                }
                if (func_ov03_02227F80(data_022502A4, 0xffff, 1, &option, 4) < 0) {
                    func_ov03_02229738(0xb);
                    FAIL(15);
                }
                func_ov03_02228004(&addr, 0, sizeof(addr));
                addr.family = 2;
                addr.addr = func_ov03_02227F2C(ip);
                addr.port = func_ov03_02227F14(AOSS_PORT);
                if (func_ov03_02227F6C(data_022502A4, &addr, 8) < 0) {
                    FAIL(15);
                }
            }
            if (func_ov03_02228964(state, &endpoints, ids[0], data_022502A4) == -1) {
                func_ov03_02229738(state + 0x1000);
                FAIL(15);
            }
            func_ov03_02228004(packet, 0, sizeof(Packet));
            func_ov03_02227E28(&fds);
            func_ov03_02227E20(data_022502A4, &fds);
            tv.sec = timeout / 1000;
            tv.usec = timeout % 1000 * 1000;
            if (func_ov03_02227F9C(data_022502A4 + 1, &fds, NULL, NULL, &tv) > 0) {
                break;
            }
            errors++;
            if (errors > send.count) {
                if (state == STAGE_HELLO) {
                    func_ov03_02229738(0xf);
                } else if (state == STAGE_SECURITY) {
                    func_ov03_02229738(0x10);
                } else {
                    func_ov03_02229738(0x11);
                }
                result = -1;
                goto end;
            }
            func_ov03_0222A428(send.time);
        }
        fromLength = 8;
        r = func_ov03_02227FE8(data_022502A4, packet->data, AOSS_PACKET_SIZE, 0, &from, &fromLength);
        packet->sock = data_022502A4;
        packet->length = func_ov03_02227EC4(r);
        newState = func_ov03_022292F8(state, packet, &errors, ids[0], data_022502A4);
        if (newState == STATE_DONE) {
            result = 0;
            break;
        }
        if (newState == -1) {
            result = -1;
            break;
        }
        if (state != newState) {
            if (newState == STAGE_END) {
                /* the access point has taken its settings: connect again */
                if (data_022502A4 != -1) {
                    func_ov03_02227F64(data_022502A4);
                }
                data_022502A4 = -1;
                if (func_ov03_02228048() != 0) {
                    FAIL(15);
                }
                i = 0;
                func_ov03_022293B4(4);
                for (;;) {
                    if (data_02251524 != NULL) {
                        func_ov03_0222A3E4(data_02251524);
                        data_02251524 = NULL;
                    }
                    if (func_ov03_0222A614(&data_02251524) == -1) {
                        FAIL(15);
                    }
                    r = func_ov03_02229470(data_02251524);
                    if (r == SCAN_SEVERAL) {
                        FAIL(2);
                    }
                    if (r == SCAN_ONE) {
                        break;
                    }
                    if (i >= scan.count) {
                        FAIL(1);
                    }
                    func_ov03_0222A428(scan.time);
                    i++;
                }
                data_0225152C = func_ov03_0222A3F8(sizeof(Ov03AossLink));
                if (data_0225152C == NULL) {
                    FAIL(15);
                }
                func_ov03_02228004(data_0225152C, 0, sizeof(Ov03AossLink));
                for (i = 0; i < scan.count; i++) {
                    r = func_ov03_0222A430(&target, data_0225152C);
                    if (r == -1) {
                        FAIL(15);
                    }
                    if (r == 0) {
                        if (r != 0 || data_0225152C->connected == 1) {
                            break;
                        }
                    }
                    func_ov03_0222A428(scan.time);
                }
                if (i == scan.count) {
                    FAIL(15);
                }
                if (func_ov03_02228074(ip, data_0225154C.netmask, ip) != 0) {
                    func_ov03_02229738(0xc);
                    FAIL(15);
                }
                func_ov03_02229798();
                data_022502A4 = func_ov03_02227F78(2, 2, 0);
                if (data_022502A4 < 0) {
                    FAIL(15);
                }
                if (func_ov03_02227F80(data_022502A4, 0xffff, 1, &option, 4) < 0) {
                    func_ov03_02229738(0xb);
                    FAIL(15);
                }
                func_ov03_02228004(&addr, 0, sizeof(addr));
                addr.family = 2;
                addr.addr = func_ov03_02227F2C(ip);
                addr.port = func_ov03_02227F14(AOSS_PORT);
                if (func_ov03_02227F6C(data_022502A4, &addr, 8) < 0) {
                    FAIL(15);
                }
            }
            state = newState;
            continue;
        }
        state = newState;
        if (errors > send.count) {
            if (state == STAGE_HELLO) {
                func_ov03_02229738(0xf);
            } else if (state == STAGE_SECURITY) {
                func_ov03_02229738(0x10);
            } else {
                func_ov03_02229738(0x11);
            }
            result = -1;
            break;
        }
        func_ov03_0222A428(send.time);
    }
end:
    if (data_022502A4 != -1) {
        func_ov03_02227F64(data_022502A4);
    }
    data_022502A4 = -1;
    if (func_ov03_02228048() != 0) {
        FAIL(15);
    }
    if (result != 0) {
        u8 code;

        switch (func_ov03_0222972C()) {
        case 0xf:
            code = 3;
            break;
        case 0x10:
            code = 4;
            break;
        case 0x11:
            code = 5;
            break;
        case 0x14:
            code = 7;
            break;
        case 0x15:
            code = 8;
            break;
        default:
            code = 15;
            break;
        }
        FAIL(code);
    }
    if (func_ov03_0222951C(info) != 0) {
        FAIL(6);
    }
    return 0;
}

/* 0x022297D0 aoss_IP_sta: the next address of the subnet, or its first one behind the last */
u32 func_ov03_022297D0(u32 addr, u32 netmask)
{
    u32 network = addr & netmask;
    u32 next = network | ((addr & ~netmask) + 1);
    u32 last = network | ~netmask;

    if (next < last) {
        return next;
    }
    return network | 1;
}

/* 0x02229798 aoss_release */
void func_ov03_02229798(void)
{
    if (data_0225152C != NULL) {
        func_ov03_0222A3E4(data_0225152C);
        data_0225152C = NULL;
    }
    if (data_02251524 != NULL) {
        func_ov03_0222A3E4(data_02251524);
        data_02251524 = NULL;
    }
}

/* 0x02229744 aoss_data_init */
void func_ov03_02229744(AossInfo *info)
{
    func_ov03_02228004(data_02251538, 0, 8);
    data_02251530 = 1;
    func_ov03_02228004(&data_0225154C, 0, sizeof(data_0225154C));
    data_0225154C.data = info->product.productName;
    data_0225154C.length = info->product.dataLength;
    data_0225154C.wanted = info->supportSecurity & 0xf;
    data_0225154C.version = info->product.dataType;
    data_0225154C.found = 0;
    data_0225154C.addr = AOSS_ROUTER_ADDR;
    data_0225154C.reconnected = 0;
}

/* 0x02229738 aoss_set_error */
void func_ov03_02229738(s32 error)
{
    data_02251530 = error;
}

/* 0x0222972C aoss_get_error */
s32 func_ov03_0222972C(void)
{
    return data_02251530;
}

/* 0x0222951C AOSS_seq_data_copy: gives the caller the keys, if they are text; 0 = done */
s32 func_ov03_0222951C(AossInfo *info)
{
    Keys *keys = &info->keys;
    WepSettings *wep40 = &data_02251C4C[0].wep40;
    WepSettings *wep104 = &data_02251C4C[0].wep104;
    WpaSettings *tkip = &data_02251C4C[0].tkip;
    WpaSettings *aes = &data_02251C4C[0].aes;

    if (keys == NULL) {
        return -1;
    }
    info->supportSecurity = data_0225154C.wanted & data_0225154C.found;
    func_ov03_02228004(keys, 0, sizeof(Keys));
    if (info->supportSecurity & TYPE_WEP40) {
        func_ov03_02228010(keys->wep40Key[0], wep40->keys[0], wep40->keyLength);
        func_ov03_02228010(keys->wep40Key[1], wep40->keys[1], wep40->keyLength);
        func_ov03_02228010(keys->wep40Key[2], wep40->keys[2], wep40->keyLength);
        func_ov03_02228010(keys->wep40Key[3], wep40->keys[3], wep40->keyLength);
        if (func_ov03_022294F8((u8 *)wep40->ssid, func_ov03_02227EB0(wep40->ssid)) != 0) {
            goto fail;
        }
        func_ov03_02228010(keys->wep40Ssid, wep40->ssid, func_ov03_02227EB0(wep40->ssid));
    }
    if (info->supportSecurity & TYPE_WEP104) {
        func_ov03_02228010(keys->wep104Key[0], wep104->keys[0], wep104->keyLength);
        func_ov03_02228010(keys->wep104Key[1], wep104->keys[1], wep104->keyLength);
        func_ov03_02228010(keys->wep104Key[2], wep104->keys[2], wep104->keyLength);
        func_ov03_02228010(keys->wep104Key[3], wep104->keys[3], wep104->keyLength);
        if (func_ov03_022294F8((u8 *)wep104->ssid, func_ov03_02227EB0(wep104->ssid)) != 0) {
            goto fail;
        }
        func_ov03_02228010(keys->wep104Ssid, wep104->ssid, func_ov03_02227EB0(wep104->ssid));
    }
    if (info->supportSecurity & TYPE_TKIP) {
        if (func_ov03_022294F8(tkip->key, tkip->keyLength - 1) != 0) {
            goto fail;
        }
        func_ov03_02228010(keys->tkipKey, tkip->key, tkip->keyLength);
        if (func_ov03_022294F8((u8 *)tkip->ssid, func_ov03_02227EB0(tkip->ssid)) != 0) {
            goto fail;
        }
        func_ov03_02228010(keys->tkipSsid, tkip->ssid, func_ov03_02227EB0(tkip->ssid));
    }
    if (info->supportSecurity & TYPE_AES) {
        if (func_ov03_022294F8(aes->key, aes->keyLength - 1) != 0) {
            goto fail;
        }
        func_ov03_02228010(keys->aesKey, aes->key, aes->keyLength);
        if (func_ov03_022294F8((u8 *)aes->ssid, func_ov03_02227EB0(aes->ssid)) != 0) {
            goto fail;
        }
        func_ov03_02228010(keys->aesSsid, aes->ssid, func_ov03_02227EB0(aes->ssid));
    }
    info->result = 0;
    return 0;

fail:
    func_ov03_02228004(keys, 0, sizeof(Keys));
    return -1;
}

/* 0x022294F8 aoss_check_str: 0 = only characters from 0x20 to 0x7f */
s32 func_ov03_022294F8(const u8 *text, s32 length)
{
    s32 i;

    for (i = 0; i < length; i++) {
        u8 c = *text++;

        if (c < 0x20 || c > 0x7f) {
            return -1;
        }
    }
    return 0;
}

/* 0x02229470 checkAP: how many access points of the scan are named ESSID-AOSS */
s32 func_ov03_02229470(const Ov03AossApList *list)
{
    s32 count;
    s32 result = SCAN_ONE;
    s32 i;
    s32 found = 0;

    count = list->count;
    if (count == 0) {
        return SCAN_NONE;
    }
    if (list->count > 0x40) {
        count = 0x40;
    }
    for (i = 0; i < count; i++) {
        if (list->aps[i].capability & 1) {
            if (list->aps[i].ssidLength == func_ov03_02227EB0(AOSS_SSID)) {
                if (func_ov03_02228020(list->aps[i].ssid, (u8 *)AOSS_SSID, func_ov03_02227EB0(AOSS_SSID)) == 0) {
                    found++;
                }
            }
        }
    }
    if (found > 1) {
        result = SCAN_SEVERAL;
    }
    if (found == 0) {
        result = SCAN_NONE;
    }
    return result;
}

/* 0x02229424 AOSS_set_APInfo */
s32 func_ov03_02229424(Ov03AossTarget *target)
{
    target->ssidLength = func_ov03_02227EB0(AOSS_SSID);
    func_ov03_02228010(target->ssid, AOSS_SSID, target->ssidLength);
    target->authAlgo = 1;
    target->keyLength = func_ov03_02227EB0(AOSS_KEY);
    if (target->keyLength > 13) {
        return -1;
    }
    func_ov03_02228010(target->key, AOSS_KEY, target->keyLength);
    return 0;
}

/* 0x022293EC MakeSendSeqID: ids of 8 bytes, this console's address and a random number */
void func_ov03_022293EC(s32 count, u8 *ids, const u8 *mac)
{
    s32 i;

    for (i = 0; i < count; i++) {
        func_ov03_02228010(ids, mac, 6);
        *(u16 *)(ids + 6) = func_ov03_02227E34();
        *(u16 *)(ids + 6) = func_ov03_02227F14(*(u16 *)(ids + 6));
        ids += 8;
    }
}

/* 0x022293B4 AOSS_StatusExclusion: tells a new mode; -1 = forget the last one */
s32 func_ov03_022293B4(s32 mode)
{
    if (mode == -1) {
        data_022502AC = mode;
        return 0;
    }
    if (data_022502AC != mode) {
        data_022502AC = mode;
        return func_ov03_0222A40C(mode);
    }
    return 0;
}

/* 0x022292F8 RecvMessage: the new state */
s32 func_ov03_022292F8(s32 state, Packet *packet, s32 *errors, const u8 *ids, s32 sock)
{
    Header *header = (Header *)packet->data;

    if (func_ov03_02227EC4(header->version) < 1) {
        (*errors)++;
        return state;
    }
    if (header->protocol != AOSS_PROTOCOL) {
        (*errors)++;
        return state;
    }
    if (func_ov03_02228F0C(packet->data) > 0) {
        (*errors)++;
        return state;
    }
    switch (func_ov03_02227EC4(header->command)) {
    case 0x1010:
        state = func_ov03_022291E8(state, packet, errors, ids);
        break;
    case 0x2010:
        state = func_ov03_022290E0(state, packet, errors, ids);
        break;
    case 0x3010:
        state = func_ov03_0222901C(state, packet, errors, ids);
        break;
    }
    return state;
}

/* 0x022291E8 AstsSetInitRes */
s32 func_ov03_022291E8(s32 state, Packet *packet, s32 *errors, const u8 *ids)
{
    Record *record;
    Header *header;
    s32 result;

    if (state != STAGE_HELLO) {
        (*errors)++;
        return state;
    }
    header = (Header *)packet->data;
    record = (Record *)(packet->data + sizeof(Header));
    if (func_ov03_02228E70(ids, header->id) < 0) {
        (*errors)++;
        return state;
    }
    if (func_ov03_02227EC4(record->length) == 0) {
        (*errors)++;
        return state;
    }
    if (record->type == RECORD_STATUS) {
        s32 *status = &record->payload.status; /* the ROM keeps this address in a register (02229246) */

        if (func_ov03_02227EDC(*status) == -2) {
            func_ov03_02229738(0x14);
        } else if (func_ov03_02227EDC(*status) == -3) {
            func_ov03_02229738(0x15);
        } else {
            func_ov03_02229738(0x18);
        }
        return -1;
    }
    if (record->type != RECORD_HELLO) {
        (*errors)++;
        return state;
    }
    result = func_ov03_02228D98(record->payload.items, (Hello *)data_022515CC[0]);
    if (result < 0) {
        if (result == -2) {
            func_ov03_02229738(0x16);
            return -1;
        }
        (*errors)++;
        return state;
    }
    data_02251520 = func_ov03_022289C8(func_ov03_02227EC4(header->cryptType));
    *errors = 0;
    return STAGE_SECURITY;
}

/* 0x022290E0 AstsSetSecureRes */
s32 func_ov03_022290E0(s32 state, Packet *packet, s32 *errors, const u8 *ids)
{
    Record *record;
    Header *header;

    if (state != STAGE_SECURITY) {
        (*errors)++;
        return state;
    }
    header = (Header *)packet->data;
    record = (Record *)(packet->data + sizeof(Header));
    if (func_ov03_02228E70(ids + 8, header->id) < 0) {
        (*errors)++;
        return state;
    }
    if (func_ov03_02227EC4(record->length) == 0) {
        (*errors)++;
        return state;
    }
    if (record->type == RECORD_STATUS) {
        if (func_ov03_02227EDC(record->payload.status) == -2) {
            func_ov03_02229738(0x14);
        } else if (func_ov03_02227EDC(record->payload.status) == -3) {
            func_ov03_02229738(0x15);
        } else {
            func_ov03_02229738(0x18);
        }
        return -1;
    }
    func_ov03_02228004(data_02251C4C, 0, sizeof(data_02251C4C));
    if (func_ov03_022289D8(0, (u8 *)record, func_ov03_02227EC4(header->size), data_02251C4C, data_022515CC) < 0) {
        (*errors)++;
        return state;
    }
    if ((data_0225154C.found & data_0225154C.wanted) == 0) {
        return state;
    }
    *errors = 0;
    return STAGE_END;
}

/* 0x0222901C AstsRestartRes */
s32 func_ov03_0222901C(s32 state, Packet *packet, s32 *errors, const u8 *ids)
{
    Record *record;
    Header *header;

    if (state != STAGE_END) {
        (*errors)++;
        return state;
    }
    record = (Record *)(packet->data + sizeof(Header));
    header = (Header *)packet->data;
    if (func_ov03_02228E70(ids + 16, header->id) < 0) {
        (*errors)++;
        return state;
    }
    if (record->type != RECORD_STATUS) {
        (*errors)++;
        return state;
    }
    if (func_ov03_02227EC4(record->length) == 0) {
        (*errors)++;
        return state;
    }
    if (func_ov03_02227EDC(record->payload.status) == 0) {
        return STATE_DONE;
    }
    if (func_ov03_02227EDC(record->payload.status) == -2) {
        func_ov03_02229738(0x14);
        return -1;
    }
    if (func_ov03_02227EDC(record->payload.status) == -3) {
        func_ov03_02229738(0x15);
        return -1;
    }
    func_ov03_02229738(0x18);
    return -1;
}

/* 0x02228F0C DecodePacket: checks the id of a message and decrypts its body; 0 = fit, above 0 = ignore the message */
s32 func_ov03_02228F0C(u8 *data)
{
    CryptBody *body = (CryptBody *)(data + sizeof(Header));
    Header *header = (Header *)data;
    s32 length;
    u8 *buffer;
    u8 id[8];
    s32 result;

    func_ov03_02228010(id, header->id, 8);
    if (func_ov03_022281C8(id, 8, AOSS_KEY, func_ov03_02227EB0(AOSS_KEY)) == -1) {
        func_ov03_02229738(2);
        return -100;
    }
    result = func_ov03_02228EC4(func_ov03_02227EC4(header->command), id);
    if (result != 0) {
        return result;
    }
    if (func_ov03_02227EC4(header->command) == 0x1000) {
        func_ov03_02228010(data_02251538, id, 8);
    }
    if ((func_ov03_02227EC4(header->cryptType) & 0xf) == 0) {
        return 0;
    }
    length = func_ov03_02227EC4(body->size);
    buffer = func_ov03_0222A3F8(length);
    if (buffer == NULL) {
        func_ov03_02229738(2);
        return 100;
    }
    if (func_ov03_022283E0(body->data, buffer, length, header->checksum, body->iv, data_02251538, 8) < 0) {
        func_ov03_0222A3E4(buffer);
        if (func_ov03_0222972C() == 2) {
            return 100;
        }
        return 200;
    }
    func_ov03_02228010(body, buffer, length);
    header->size = func_ov03_02227F14(length);
    func_ov03_0222A3E4(buffer);
    return 0;
}

/* 0x02228EC4 CheckSeqID: 0 = from the access point we talk to, 1 = from another one, 2 = there is none yet */
s32 func_ov03_02228EC4(s32 command, const u8 *id)
{
    s32 result = 0;
    s32 i = 0;
    s32 known = 0;

    for (i = 0; i < 6; i++) {
        if (data_02251538[i] != 0) {
            known = 1;
            break;
        }
    }
    if (known != 0) {
        if (func_ov03_02228020(data_02251538, id, 6) != 0) {
            result = 1;
        }
    } else {
        if (command != 0x1000) {
            result = 2;
        }
    }
    return result;
}

/* 0x02228E70 CheckRecvSeqID: 0 = the id that was sent, its number one higher */
s32 func_ov03_02228E70(const u8 *expected, u8 *received)
{
    s32 result = 0;
    s32 sent;
    s32 answered;

    func_ov03_022281C8(received, 8, AOSS_KEY, func_ov03_02227EB0(AOSS_KEY));
    if (func_ov03_02228020(expected, received, 6) != 0) {
        result = -1;
    } else {
        sent = func_ov03_02227EC4(*(u16 *)(expected + 6));
        answered = func_ov03_02227EC4(*(u16 *)(received + 6));
        if (sent + 1 != answered) {
            result = -2;
        }
    }
    return result;
}

/* 0x02228D98 GetProductInfo: 0 = all items read */
s32 func_ov03_02228D98(const Item *items, Hello *hello)
{
    const Item *item;
    s32 length;

    func_ov03_02228004(hello, 0, sizeof(Hello));
    item = items;
    while (1) {
        length = func_ov03_02227EC4(item->length);
        if (length <= 0) {
            return -1;
        }
        switch (item->type) {
        case 0:
            func_ov03_02228010(hello->name, item->data, length);
            break;
        case 1:
            func_ov03_02228010(hello->info, item->data, length);
            break;
        case 2:
            func_ov03_02228010(hello->extra, item->data, length);
            break;
        case 3:
        case 4: {
            s32 value = func_ov03_02227EC4(item->data[0]);

            if (value <= 0) {
                return -2;
            }
            break;
        }
        case 5:
            data_0225154C.addr = func_ov03_02227EDC(func_ov03_02228D74(item->data, length));
            break;
        case 6:
            data_0225154C.netmask = func_ov03_02227EDC(func_ov03_02228D74(item->data, length));
            break;
        default:
            return -1;
        }
        if (item->next == 0) {
            break;
        }
        item = (const Item *)((const u8 *)items + func_ov03_02227EC4(item->next));
    }
    return 0;
}

/* 0x02228D74 aoss_get_bin: the bytes as a little endian number */
u32 func_ov03_02228D74(const u8 *data, s32 length)
{
    u32 value = 0;
    s32 i = 0;
    const u8 *p = data + (length - 1);

    for (i = 0; i < length; i++) {
        value = (value << 8) + *p--;
    }
    return value;
}

/* 0x02228C10 GetWEPData: 0 = all items read */
s32 func_ov03_02228C10(const Record *record, WepSettings *settings)
{
    const Item *item = record->payload.secure.items;
    u32 length;

    while (1) {
        length = func_ov03_02227EC4(item->length);
        switch (item->type) {
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            if (length > 5) {
                return -1;
            }
            break;
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
            if (length > 13) {
                return -1;
            }
            break;
        case 0x15:
        case 0x25:
            if (length > 33) {
                return -1;
            }
            break;
        }
        switch (item->type) {
        case 0x10:
        case 0x20:
            func_ov03_02228010(settings->keys[0], item->data, length);
            settings->keyLength = length;
            break;
        case 0x11:
        case 0x21:
            func_ov03_02228010(settings->keys[1], item->data, length);
            settings->keyLength = length;
            break;
        case 0x12:
        case 0x22:
            func_ov03_02228010(settings->keys[2], item->data, length);
            settings->keyLength = length;
            break;
        case 0x13:
        case 0x23:
            func_ov03_02228010(settings->keys[3], item->data, length);
            settings->keyLength = length;
            break;
        case 0x15:
        case 0x25:
            if (length != 0 && item->data[length - 1] != 0) {
                return -1;
            }
            func_ov03_02228010(settings->ssid, item->data, length);
            break;
        default:
            return -1;
        }
        if (item->next == 0) {
            break;
        }
        item = (const Item *)((const u8 *)record->payload.secure.items + func_ov03_02227EC4(item->next));
    }
    return 0;
}

/* 0x02228B40 GetWPAData: 0 = all items read */
s32 func_ov03_02228B40(const Record *record, WpaSettings *settings)
{
    const Item *item = record->payload.secure.items;
    u32 length;

    while (1) {
        length = func_ov03_02227EC4(item->length);
        switch (item->type) {
        case 0x30:
        case 0x40:
            if (length > 64) {
                return -1;
            }
            break;
        case 0x35:
        case 0x45:
            if (length > 33) {
                return -1;
            }
            break;
        }
        switch (item->type) {
        case 0x30:
        case 0x40:
            func_ov03_02228010(settings->key, item->data, length);
            settings->keyLength = length;
            break;
        case 0x35:
        case 0x45:
            if (length != 0 && item->data[length - 1] != 0) {
                return -1;
            }
            func_ov03_02228010(settings->ssid, item->data, length);
            break;
        default:
            return -1;
        }
        if (item->next == 0) {
            break;
        }
        item = (const Item *)((const u8 *)record->payload.secure.items + func_ov03_02227EC4(item->next));
    }
    return 0;
}

/* 0x02228AFC GetBssidData */
s32 func_ov03_02228AFC(const Record *record, u8 *key)
{
    const Item *item = record->payload.secure.items;
    s32 length = func_ov03_02227EC4(item->length);

    if (length <= 0) {
        return -1;
    }
    if (item->type != 0x70) {
        return -1;
    }
    func_ov03_02228010(key, item->data, length);
    return 0;
}

/* 0x022289D8 GetSecurityData: reads the settings of a slot out of the records of a message; 0 = done */
s32 func_ov03_022289D8(s32 slot, const u8 *data, s32 length, Settings *settings, u8 (*session)[0x80])
{
    const Record *record;
    s32 step;
    s32 result;
    u32 found = 0;
    s32 size;

    if (length <= 0) {
        return -2;
    }
    while (1) {
        record = (const Record *)data;
        if (record->type == data_022502A0[slot]) {
            break;
        }
        step = func_ov03_02227EC4(record->length) + 4;
        data += step;
        length -= step;
        if (length <= 0) {
            return -4;
        }
    }
    data += 4;
    size = func_ov03_02227EC4(record->length);
    do {
        switch (((const Record *)data)->type) {
        case RECORD_WEP40:
            result = func_ov03_02228C10((const Record *)data, &settings[slot].wep40);
            found |= TYPE_WEP40;
            break;
        case RECORD_WEP104:
            result = func_ov03_02228C10((const Record *)data, &settings[slot].wep104);
            found |= TYPE_WEP104;
            break;
        case RECORD_TKIP:
            result = func_ov03_02228B40((const Record *)data, &settings[slot].tkip);
            found |= TYPE_TKIP;
            break;
        case RECORD_AES:
            result = func_ov03_02228B40((const Record *)data, &settings[slot].aes);
            found |= TYPE_AES;
            break;
        case RECORD_BSSID:
            result = func_ov03_02228AFC((const Record *)data, session[slot + 3]);
            break;
        default:
            result = -3;
            break;
        }
        if (result != 0) {
            return result;
        }
        step = func_ov03_02227EC4(((const Record *)data)->length) + 4;
        data += step;
        size -= step;
    } while (size > 0);
    data_0225154C.found |= found;
    return 0;
}

/* 0x022289C8 GetSecurityType: whether the access point wants encrypted packets */
s32 func_ov03_022289C8(s32 flags)
{
    s32 result = 0;

    if ((flags & 0x10) != 0) {
        result = 1;
    }
    return result;
}

/* 0x02228964 SendMessage */
s32 func_ov03_02228964(s32 stage, const Endpoints *endpoints, const u8 *ids, s32 sock)
{
    switch (stage) {
    case STAGE_HELLO:
        func_ov03_022293B4(2);
        return func_ov03_0222880C(endpoints, ids, sock);
    case STAGE_SECURITY:
        func_ov03_022293B4(3);
        return func_ov03_02228718(endpoints, ids, sock);
    case STAGE_END:
        func_ov03_022293B4(5);
        return func_ov03_022286A8(endpoints, ids, sock);
    }
    return -1;
}

/* 0x0222880C AstsSetInitReq */
s32 func_ov03_0222880C(const Endpoints *endpoints, const u8 *ids, s32 sock)
{
    s8 checksum = 0;
    s16 length = 0;
    s16 flags = 0;
    u8 id[8];
    Header *header = (Header *)data_02251534;
    u8 *body;
    u8 *payload;

    func_ov03_02228004(header, 0, AOSS_PACKET_SIZE);
    body = func_ov03_0222A3F8(0x210);
    if (body == NULL) {
        func_ov03_02229738(2);
        return -1;
    }
    func_ov03_02228004(body, 0, 0x210);
    payload = (u8 *)(header + 1);
    func_ov03_02228010(data_02251538, ids, 8);
    func_ov03_02228010(id, data_02251538, 8);
    length = func_ov03_0222861C(body + 4);
    if (length < 0) {
        func_ov03_02229738(3);
        if (body != NULL) {
            func_ov03_0222A3E4(body);
        }
        return -1;
    }
    body[0] = 0;
    *(u16 *)(body + 2) = func_ov03_02227F14(length);
    length += 4;
    func_ov03_022285C0(0, payload, body, &length, &flags, &checksum);
    flags |= 0x10;
    if (func_ov03_022281C8(id, 8, AOSS_KEY, sizeof(AOSS_KEY)) != 0) {
        func_ov03_02229738(2);
        if (body != NULL) {
            func_ov03_0222A3E4(body);
        }
        return -1;
    }
    func_ov03_02228560(header, 0x1000, length, flags, checksum, AOSS_PROTOCOL, id);
    length += sizeof(Header);
    func_ov03_022284F8(header, length, AOSS_TO_ALL, sock);
    if (body != NULL) {
        func_ov03_0222A3E4(body);
    }
    return 0;
}

/* 0x02228718 AstsSetSecureReq */
s32 func_ov03_02228718(const Endpoints *endpoints, const u8 *ids, s32 sock)
{
    s8 checksum = 0;
    s16 length = 0;
    s16 flags = 0;
    u8 id[8];
    struct {
        u8 type;
        u8 reserved;
        u16 length;
        u32 wanted;
    } record;
    Header *header = (Header *)data_02251534;

    func_ov03_02228004(&record, 0, sizeof(record));
    func_ov03_02228004(header, 0, AOSS_PACKET_SIZE);
    record.type = RECORD_SECURITY;
    record.reserved = 0;
    record.length = func_ov03_02227F14(4);
    record.wanted = data_0225154C.wanted;
    record.wanted = func_ov03_02227F2C(record.wanted);
    length = sizeof(record);
    func_ov03_022285C0(data_02251520, (u8 *)(header + 1), (u8 *)&record, &length, &flags, &checksum);
    func_ov03_02228010(id, ids + 8, 8);
    if (func_ov03_022281C8(id, 8, AOSS_KEY, sizeof(AOSS_KEY)) != 0) {
        func_ov03_02229738(2);
        return -1;
    }
    func_ov03_02228560(header, 0x2000, length, flags, checksum, AOSS_PROTOCOL, id);
    length += sizeof(Header);
    func_ov03_022284F8(header, length, 0, sock);
    return 0;
}

/* 0x022286A8 AstsRestartReq */
s32 func_ov03_022286A8(const Endpoints *endpoints, const u8 *ids, s32 sock)
{
    Header *header = (Header *)data_02251534;
    u8 id[8];

    func_ov03_02228004(header, 0, AOSS_PACKET_SIZE);
    func_ov03_02228010(id, ids + 16, 8);
    func_ov03_022281C8(id, 8, AOSS_KEY, func_ov03_02227EB0(AOSS_KEY));
    func_ov03_02228560(header, 0x3000, 0, 0, 0, AOSS_PROTOCOL, id);
    func_ov03_022284F8(header, sizeof(Header), 0, sock);
    return 0;
}

/* 0x0222861C SetStaData: the body of the hello, the caller's text and the item 0x60 with 14; returns its length */
s16 func_ov03_0222861C(u8 *buffer)
{
    Item *first = (Item *)buffer;
    Item *second;
    s16 length;
    s16 total;
    s16 offset;
    u32 value;

    total = 0;
    first->type = data_0225154C.version;
    first->reserved = 1;
    length = data_0225154C.length;
    func_ov03_02228010(first->data, data_0225154C.data, length);
    first->length = func_ov03_02227F14(length);
    offset = ((s16)(length + 6) + 1) / 2 * 2;
    first->next = func_ov03_02227F14(offset);
    total += offset;
    second = (Item *)(buffer + offset);
    second->type = 0x60;
    second->reserved = 0;
    second->next = func_ov03_02227F14(0);
    value = func_ov03_02227F2C(14);
    func_ov03_02228010(second->data, &value, 4);
    second->length = func_ov03_02227F14(4);
    total += 10;
    return total;
}

/* 0x022285C0 PacketDataSet */
void func_ov03_022285C0(s32 encrypt, u8 *dst, const u8 *src, s16 *length, s16 *flags, s8 *checksum)
{
    if (encrypt == 1) {
        *flags = 1;
        func_ov03_02228474(src, dst + 4, *length, (u8 *)checksum, dst + 2, data_02251538, 8);
        *(u16 *)dst = func_ov03_02227F14(*length);
        *length = *length + 4;
    } else {
        func_ov03_02228010(dst, src, *length);
    }
}

/* 0x02228560 SetPacketHeader */
void func_ov03_02228560(Header *header, s32 command, s32 length, s32 flags, s8 checksum, s8 protocol, const u8 *id)
{
    header->version = func_ov03_02227F14(1);
    header->unk02 = 0;
    header->unk04 = 0;
    header->command = func_ov03_02227F14(command);
    header->type = 0;
    header->size = func_ov03_02227F14(length);
    header->cryptType = func_ov03_02227F14(flags);
    header->checksum = checksum;
    header->protocol = protocol;
    func_ov03_02228010(header->id, id, 8);
}

/* 0x022284F8 SendPacketUDP: to everyone as long as there is no address of the access point's subnet */
s32 func_ov03_022284F8(const void *buffer, s32 length, s32 toAll, s32 sock)
{
    Ov03SockAddr to;

    func_ov03_02228004(&to, 0, sizeof(to));
    to.family = 2;
    to.port = func_ov03_02227F14(AOSS_PORT);
    to.addr = func_ov03_02227F2C(data_0225154C.addr);
    if (toAll == AOSS_TO_ALL || data_0225154C.reconnected == 0) {
        to.addr = -1;
    }
    return func_ov03_02227F84(sock, buffer, length, 0, &to, 8);
}

/* 0x02228474 EncodeRC4 */
s32 func_ov03_02228474(const u8 *in, u8 *out, u32 length, u8 *checksum, u8 *iv, const u8 *key, u32 keyLength)
{
    Rc4 rc4;
    u16 number;

    *checksum = func_ov03_022282D0(in, length);
    rc4.s = func_ov03_0222A3F8(length);
    if (rc4.s == NULL) {
        return -1;
    }
    number = func_ov03_02227E34();
    func_ov03_02228010(iv, &number, 2);
    func_ov03_02228010(data_02251568.iv, iv, 2);
    func_ov03_02228010(data_02251568.key, key, keyLength);
    func_ov03_02228374(&rc4, data_02251568.iv, keyLength + 2, length);
    func_ov03_02228344(&rc4, out, in, length);
    func_ov03_0222A3E4(rc4.s);
    return 0;
}

/* 0x022283E0 DecodeRC4: 0 = the checksum fits */
s32 func_ov03_022283E0(const u8 *in, u8 *out, u32 length, u8 checksum, const u8 *iv, const u8 *key, u32 keyLength)
{
    Rc4 rc4;
    u8 actual;

    rc4.s = func_ov03_0222A3F8(length);
    if (rc4.s == NULL) {
        func_ov03_02229738(2);
        return -1;
    }
    func_ov03_02228010(data_02251568.iv, iv, 2);
    func_ov03_02228010(data_02251568.key, key, keyLength);
    func_ov03_02228374(&rc4, data_02251568.iv, keyLength + 2, length);
    func_ov03_02228344(&rc4, out, in, length);
    actual = func_ov03_022282D0(out, length);
    if (actual != checksum) {
        func_ov03_02229738(0x12);
        func_ov03_0222A3E4(rc4.s);
        return -1;
    }
    func_ov03_0222A3E4(rc4.s);
    return 0;
}

/* 0x02228374 RC4init: RC4 with a state of n bytes instead of 256 */
void func_ov03_02228374(Rc4 *rc4, const u8 *key, u32 keyLength, u32 n)
{
    u8 *s = rc4->s;
    u32 i;
    u32 j;
    u32 k;

    rc4->j = 0;
    rc4->i = rc4->j;
    rc4->n = n;
    for (i = 0; i < n; i++) {
        s[i] = i;
    }
    j = 0;
    k = 0;
    for (i = 0; i < n; i++) {
        u8 value = s[i];
        u8 other;

        j = (j + key[k] + value) % rc4->n;
        other = s[j];
        s[j] = value;
        s[i] = other;
        k++;
        if (k >= keyLength) {
            k = 0;
        }
    }
}

/* 0x02228344 RC4encrypt */
void func_ov03_02228344(Rc4 *rc4, u8 *out, const u8 *in, u32 length)
{
    u32 i;

    for (i = 0; i < length; i++) {
        u8 key = func_ov03_022282FC(rc4);

        out[i] = key ^ in[i];
    }
}

/* 0x022282FC arcfour_byte */
u32 func_ov03_022282FC(Rc4 *rc4)
{
    u8 *s = rc4->s;
    u32 n = rc4->n;
    u8 i = (rc4->i + 1) % n;
    u8 si = s[i];
    u8 j = (si + rc4->j) % n;
    u8 sj = s[j];

    rc4->i = i;
    rc4->j = j;
    s[j] = si;
    s[i] = sj;
    return s[(si + sj) % rc4->n];
}

/* 0x022282D0 crc: the low byte of the CRC-32 */
u8 func_ov03_022282D0(const u8 *data, s32 length)
{
    return func_ov03_02228290(-1, data, length, 0, data_0225184C) ^ -1;
}

/* 0x02228290 update_crc */
u32 func_ov03_02228290(u32 crc, const u8 *data, s32 length, s32 ready, u32 *table)
{
    s32 i;

    if (ready == 0) {
        func_ov03_02228254(ready, table);
    }
    for (i = 0; i < length; i++) {
        crc = (crc >> 8) ^ table[(crc ^ data[i]) & 0xff];
    }
    return crc;
}

/* 0x02228254 make_crc_table */
void func_ov03_02228254(s32 ready, u32 *table)
{
    u32 value;
    s32 i;
    s32 bit;
    u32 polynomial;

    polynomial = 0xedb88320;
    for (i = 0; i < 256; i++) {
        value = i;
        for (bit = 0; bit < 8; bit++) {
            if (value & 1) {
                value = (value >> 1) ^ polynomial;
            } else {
                value >>= 1;
            }
        }
        table[i] = value;
    }
}

/* 0x022281C8 CryptSeqNo: scrambles a block in two rounds under a text; 0 = done */
s32 func_ov03_022281C8(u8 *block, s32 length, const char *key, s32 keyLength)
{
    char *mask = func_ov03_0222A3F8(length / 2);
    u8 *work;
    s32 round;

    if (mask == NULL) {
        return -1;
    }
    work = func_ov03_0222A3F8(length);
    if (work == NULL) {
        func_ov03_0222A3E4(mask);
        return -1;
    }
    for (round = 0; round < 2; round++) {
        func_ov03_0222817C(round, mask, length, key, keyLength);
        func_ov03_02228150(mask, block, length);
        func_ov03_02228114(block, length, work);
    }
    func_ov03_0222A3E4(mask);
    func_ov03_0222A3E4(work);
    return 0;
}

/* 0x0222817C MakeKey */
void func_ov03_0222817C(s32 round, char *out, s32 length, const char *key, s32 keyLength)
{
    s32 half = length / 2;
    s32 k = round % keyLength;
    s32 i;

    for (i = 0; i < half; i++) {
        out[i] = i;
        out[i] ^= key[k++];
        if (k >= keyLength) {
            k = 0;
        }
    }
}

/* 0x02228150 AddKey */
void func_ov03_02228150(const char *mask, u8 *block, s32 length)
{
    s32 half = length / 2;
    s32 i;

    for (i = 0; i < half; i++) {
        block[half + i] ^= mask[i];
    }
}

/* 0x02228114 Rotate: exchanges the halves */
void func_ov03_02228114(u8 *block, s32 length, u8 *work)
{
    s32 half = length / 2;

    func_ov03_02228010(work, block + half, half);
    func_ov03_02228010(work + half, block, half);
    func_ov03_02228010(block, work, length);
}

/* 0x022280F0 Alloc, for the socket library */
void *func_ov03_022280F0(u32 name, s32 size)
{
    if (size > 0) {
        return data_022522EC(size);
    }
    return NULL;
}

/* 0x022280D8 Free */
void func_ov03_022280D8(u32 name, void *p, s32 size)
{
    data_022522F8(p);
}

/* 0x02228074 AOSS_SetIPAddr: starts the socket library with a fixed address */
s32 func_ov03_02228074(u32 addr, u32 netmask, u32 router)
{
    data_022502B0.addr = func_ov03_02227F2C(addr);
    data_022502B0.netmask = func_ov03_02227F2C(netmask);
    data_022502B0.router = func_ov03_02227F2C(router);
    if (sub_0208da00(&data_022502B0) < 0) {
        return -1;
    }
    if (data_021f34a0 == 0) {
        do {
            sub_02004b48(100);
        } while (data_021f34a0 == 0);
    }
    return 0;
}

/* 0x02228048 AOSS_Disconnect */
s32 func_ov03_02228048(void)
{
    if (sub_0208d9f4() < 0) {
        return -1;
    }
    if (func_ov03_0222A7A4() != 0) {
        return -1;
    }
    return 0;
}

/* 0x02228020 AOSS_Memcmp */
s32 func_ov03_02228020(const u8 *a, const u8 *b, s32 size)
{
    s32 difference = 0;

    while (size-- > 0 && (difference = *a - *b) == 0) {
        a++;
        b++;
    }
    return difference;
}

/* 0x02228010 AOSS_Memcpy */
void func_ov03_02228010(void *dst, const void *src, u32 size)
{
    sub_020075bc(src, dst, size);
}

/* 0x02228004 AOSS_Memset */
void func_ov03_02228004(void *dst, s32 value, u32 size)
{
    sub_02007528(dst, value, size);
}

/* 0x02227FE8 AOSS_Recvfrom */
s32 func_ov03_02227FE8(s32 sock, void *buffer, s32 size, s32 flags, Ov03SockAddr *from, s32 *fromLength)
{
    from->len = *fromLength;
    return sub_0208dfc0(sock, buffer, size, flags, from);
}

/* 0x02227F9C AOSS_Select: waits for one descriptor to be ready */
s32 func_ov03_02227F9C(s32 count, Ov03PollFd *readFds, void *writeFds, void *exceptFds, TimeVal *timeout)
{
    Ov03PollFd fd;
    long long ticks = 0;
    s32 part;

    fd = *readFds;
    part = timeout->sec * 33514000 / 64;
    ticks += part;
    part = timeout->usec * 33514000 / 64;
    ticks += part;
    return sub_0208d7ec(&fd, 1, ticks);
}

/* 0x02227F84 AOSS_Sendto */
s32 func_ov03_02227F84(s32 sock, const void *buffer, s32 size, s32 flags, Ov03SockAddr *to, s32 toLength)
{
    to->len = toLength;
    return sub_0208df10(sock, buffer, size, flags, to);
}

/* 0x02227F80 AOSS_Setsockopt: the socket library has no options. A bug of the original: the caller tests the result,
 * but nothing sets it (the ROM has only the return) */
s32 func_ov03_02227F80(s32 sock, s32 level, s32 name, const void *value, s32 length)
{
}

/* 0x02227F78 AOSS_Socket */
s32 func_ov03_02227F78(s32 domain, s32 type, s32 protocol)
{
    return sub_0208e110(domain, type, protocol);
}

/* 0x02227F6C AOSS_Bind */
s32 func_ov03_02227F6C(s32 sock, Ov03SockAddr *addr, u8 length)
{
    addr->len = length;
    return sub_0208e0e4(sock, addr);
}

/* 0x02227F64 AOSS_Close */
s32 func_ov03_02227F64(s32 sock)
{
    return sub_0208def8(sock);
}

/* 0x02227F2C AOSS_Htonl */
u32 func_ov03_02227F2C(u32 value)
{
    u32 a = (value << 24) & 0xff000000;
    u32 b = (value << 8) & 0xff0000;
    u32 c = (value >> 24) & 0xff;
    u32 d = (value >> 8) & 0xff00;
    c = c | d;
    b = b | c;
    a = a | b;
    return a;
}

/* 0x02227F14 AOSS_Htons */
u16 func_ov03_02227F14(u16 value)
{
    u32 high = (value >> 8) & 0xff;
    u32 low = (value << 8) & 0xff00;
    return high | low;
}

/* 0x02227EDC AOSS_Ntohl */
u32 func_ov03_02227EDC(u32 value)
{
    u32 a = (value << 24) & 0xff000000;
    u32 b = (value << 8) & 0xff0000;
    u32 c = (value >> 24) & 0xff;
    u32 d = (value >> 8) & 0xff00;
    c = c | d;
    b = b | c;
    a = a | b;
    return a;
}

/* 0x02227EC4 AOSS_Ntohs */
u16 func_ov03_02227EC4(u16 value)
{
    u32 high = (value >> 8) & 0xff;
    u32 low = (value << 8) & 0xff00;
    return high | low;
}

/* 0x02227EB0 AOSS_Strlen */
s32 func_ov03_02227EB0(const char *text)
{
    s32 length = 0;

    while (text[length] != 0) {
        length++;
    }
    return length;
}

/* 0x02227E34 AOSS_Rand: a linear congruential generator, the time of day is the seed */
u16 func_ov03_02227E34(void)
{
    RtcTime time;

    if (data_02251528 == 0) {
        u32 seed = 0;

        func_ov03_02228004(&time, 0, sizeof(time));
        if (sub_0200e6a0(&time) == 0) {
            seed += time.hour << 10;
            seed += time.minute << 3;
            seed += time.second;
        }
        data_02251540.state = seed;
        data_02251540.mul = 0x5d588b65;
        data_02251540.add = 0x269ec3;
        data_02251528 = 1;
    }
    data_02251540.state = data_02251540.add + data_02251540.mul * data_02251540.state;
    return ((data_02251540.state >> 16) * 0x7fff) >> 16;
}

/* 0x02227E28 AOSS_FD_ZERO */
void func_ov03_02227E28(Ov03PollFd *fd)
{
    fd->fd = 0;
    fd->events = 0;
    fd->revents = 0;
}

/* 0x02227E20 AOSS_FD_SET */
void func_ov03_02227E20(s32 sock, Ov03PollFd *fd)
{
    fd->fd = sock;
    fd->events = 1;
}
