/* aoss.c (ov03, 0x02227E20): the AOSS client (aoss.c of Nintendo's DWC utility), Buffalo's one-touch setup. It looks for the access point named
 * ESSID-AOSS, joins it with a fixed WEP key and talks to it in UDP packets on port 22416 in three stages: hello, security settings, end.
 * The packets are encrypted with RC4 under the id of the access point; the result are the keys of the network.
 * Our own C. File border, names in the comments and struct fields from pokebw2, lib/dwcutil/src/aoss.c (a newer version).
 * THUMB code. Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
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
    u16 unused2; /* SetPacketHeader sets both to 0, nobody reads them */
    u16 unused4;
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
    s32 unused8;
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
    u32 pad4[3];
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

s32 RTC_GetTime(RtcTime *time); /* RTC_GetTime */

void AOSS_FD_SET(s32 sock, Ov03PollFd *fd);
void AOSS_FD_ZERO(Ov03PollFd *fd);
u16 AOSS_Rand(void);
s32 AOSS_Strlen(const char *text);
u16 AOSS_Ntohs(u16 value);
u32 AOSS_Ntohl(u32 value);
u16 AOSS_Htons(u16 value);
u32 AOSS_Htonl(u32 value);
s32 AOSS_Close(s32 sock);
s32 AOSS_Bind(s32 sock, Ov03SockAddr *addr, u8 length);
s32 AOSS_Socket(s32 domain, s32 type, s32 protocol);
s32 AOSS_Setsockopt(s32 sock, s32 level, s32 name, const void *value, s32 length);
s32 AOSS_Sendto(s32 sock, const void *buffer, s32 size, s32 flags, Ov03SockAddr *to, s32 toLength);
s32 AOSS_Select(s32 count, Ov03PollFd *readFds, void *writeFds, void *exceptFds, TimeVal *timeout);
s32 AOSS_Recvfrom(s32 sock, void *buffer, s32 size, s32 flags, Ov03SockAddr *from, s32 *fromLength);
void AOSS_Memset(void *dst, s32 value, u32 size);
void AOSS_Memcpy(void *dst, const void *src, u32 size);
s32 AOSS_Memcmp(const u8 *a, const u8 *b, s32 size);
s32 AOSS_Disconnect(void);
s32 AOSS_SetIPAddr(u32 addr, u32 netmask, u32 router);
void aoss_Free(u32 name, void *p, s32 size);
void *aoss_Alloc(u32 name, s32 size);
void Rotate(u8 *block, s32 length, u8 *work);
void AddKey(const char *mask, u8 *block, s32 length);
void MakeKey(s32 round, char *out, s32 length, const char *key, s32 keyLength);
s32 CryptSeqNo(u8 *block, s32 length, const char *key, s32 keyLength);
void make_crc_table(s32 ready, u32 *table);
u32 update_crc(u32 crc, const u8 *data, s32 length, s32 ready, u32 *table);
u8 aoss_crc(const u8 *data, s32 length);
u32 arcfour_byte(Rc4 *rc4);
void RC4encrypt(Rc4 *rc4, u8 *out, const u8 *in, u32 length);
void RC4init(Rc4 *rc4, const u8 *key, u32 keyLength, u32 n);
s32 DecodeRC4(const u8 *in, u8 *out, u32 length, u8 checksum, const u8 *iv, const u8 *key, u32 keyLength);
s32 EncodeRC4(const u8 *in, u8 *out, u32 length, u8 *checksum, u8 *iv, const u8 *key, u32 keyLength);
s32 SendPacketUDP(const void *buffer, s32 length, s32 toAll, s32 sock);
void SetPacketHeader(Header *header, s32 command, s32 length, s32 flags, s8 checksum, s8 protocol, const u8 *id);
void PacketDataSet(s32 encrypt, u8 *dst, const u8 *src, s16 *length, s16 *flags, s8 *checksum);
s16 SetStaData(u8 *buffer);
s32 AstsRestartReq(const Endpoints *endpoints, const u8 *ids, s32 sock);
s32 AstsSetSecureReq(const Endpoints *endpoints, const u8 *ids, s32 sock);
s32 AstsSetInitReq(const Endpoints *endpoints, const u8 *ids, s32 sock);
s32 SendMessage(s32 stage, const Endpoints *endpoints, const u8 *ids, s32 sock);
s32 GetSecurityType(s32 flags);
s32 GetSecurityData(s32 slot, const u8 *data, s32 length, Settings *settings, u8 (*session)[0x80]);
s32 GetBssidData(const Record *record, u8 *key);
s32 GetWPAData(const Record *record, WpaSettings *settings);
s32 GetWEPData(const Record *record, WepSettings *settings);
u32 aoss_get_bin(const u8 *data, s32 length);
s32 GetProductInfo(const Item *items, Hello *hello);
s32 CheckRecvSeqID(const u8 *expected, u8 *received);
s32 CheckSeqID(s32 command, const u8 *id);
s32 DecodePacket(u8 *data);
s32 AstsRestartRes(s32 state, Packet *packet, s32 *errors, const u8 *ids);
s32 AstsSetSecureRes(s32 state, Packet *packet, s32 *errors, const u8 *ids);
s32 AstsSetInitRes(s32 state, Packet *packet, s32 *errors, const u8 *ids);
s32 RecvMessage(s32 state, Packet *packet, s32 *errors, const u8 *ids, s32 sock);
s32 AOSS_StatusExclusion(s32 mode);
void MakeSendSeqID(s32 count, u8 *ids, const u8 *mac);
s32 AOSS_set_APInfo(Ov03AossTarget *target);
s32 checkAP(const Ov03AossApList *list);
s32 aoss_check_str(const u8 *text, s32 length);
s32 AOSS_seq_data_copy(AossInfo *info);
s32 aoss_get_error(void);
void aoss_set_error(s32 error);
void aoss_data_init(AossInfo *info);
void aoss_release(void);
u32 aoss_IP_sta(u32 addr, u32 netmask);
s32 AOSS_Init_old(AossInfo *info);
void AOSS_FREE(void *p);
void *AOSS_MALLOC(u32 size);

/* In the order of the public version, which gives the ROM's layout (the compiler sorts by size and mixes equal sizes) */
/* 0x022502A8 */
Retry sDefaultRetry = { -1, -1 }; /* sDefaultRetry */
/* 0x022502A0 */
u8 AttrNo[3] = { 9, 8, 0 }; /* sRecordType: the record of each slot of settings */
/* 0x022502A4 */
s32 s_sFd = -1; /* the socket */
/* 0x022502AC */
s32 aoss_before = -1; /* the mode last told to aosslink.c */
/* 0x022502B0 */
Ov03SocConfig soconfig = { 0, 0x100, aoss_Alloc, aoss_Free, 0, 0, 0, 0, 0, 0, 0x1000, 0x1000 }; /* sSocConfig */

/* 0x02251568 */
CipherKey TANE; /* sCipherKey */
/* 0x02251538 */
u8 gSeqID[8]; /* sPeerMac: the id of the access point */
/* 0x02251C4C */
Settings SecurityInfo[2]; /* sApInfo */
/* 0x0225184C */
u32 crc_table[256]; /* sCrcTable */
/* 0x022515CC */
u8 ProductInfo[5][0x80]; /* sSession: the hello in the first ones, then the BSSIDs */
/* 0x02251520 */
s32 SecurityType; /* encrypt the packets */
/* 0x02251524 */
Ov03AossApList *bssList; /* the scan */
/* 0x02251528 */
s32 initflg; /* the random numbers have their seed */
/* 0x0225152C */
Ov03AossLink *linkInfo;
/* 0x02251530 */
s32 gError; /* the error */
/* 0x02251534 */
Packet *s_buf;
/* 0x02251540 */
Random randContext;
/* 0x0225154C */
Request gData;

/* 0x0222A3F8 AOSS_MALLOC */
void *AOSS_MALLOC(u32 size)
{
    return aosslink_AOSSi_Alloc(size);
}

/* 0x0222A3E4 AOSS_FREE */
void AOSS_FREE(void *p)
{
    AOSSi_Free(p);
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
s32 AOSSi_Init(AossInfo *info)
{
    s32 valid;
    s32 result;

    valid = CheckInfo(info);
    if (aosslink_AOSSi_Alloc == NULL || AOSSi_Free == NULL) {
        valid = -1;
    }
    if (valid == -1) {
        info->result = 15;
        aoss_release();
        return -1;
    }
    s_buf = AOSS_MALLOC(sizeof(Packet));
    if (s_buf == NULL) {
        info->result = 15;
        aoss_release();
        return -1;
    }
    AOSS_StatusExclusion(-1);
    result = AOSS_Init_old(info);
    AOSS_FREE(s_buf);
    aoss_release();
    if (s_sFd != -1) {
        AOSS_Close(s_sFd);
    }
    return result;
}

#define FAIL(code)            \
    do {                      \
        info->result = (code); \
        aoss_release(); \
        return -1;            \
    } while (0)

/* 0x022297F0 AOSS_Init_old: the whole talk with the access point */
s32 AOSS_Init_old(AossInfo *info)
{
    Retry scan = sDefaultRetry;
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
    AOSS_Memset(ids, 0, sizeof(ids));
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
    aoss_data_init(info);
    if ((gData.wanted & TYPE_WEP40) != TYPE_WEP40) {
        aoss_set_error(0x13);
        FAIL(15);
    }
    i = 0;
    AOSS_StatusExclusion(0);
    for (;;) {
        if (bssList != NULL) {
            AOSS_FREE(bssList);
            bssList = NULL;
        }
        if (AOSSi_WLANGetBSSList(&bssList) == -1) {
            FAIL(15);
        }
        r = checkAP(bssList);
        if (r == SCAN_SEVERAL) {
            FAIL(2);
        }
        if (r == SCAN_ONE) {
            break;
        }
        if (i >= scan.count) {
            FAIL(1);
        }
        AOSSi_Sleep(scan.time);
        i++;
    }
    AOSS_StatusExclusion(1);
    AOSS_Memset(&target, 0, sizeof(target));
    if (AOSS_set_APInfo(&target) != 0) {
        FAIL(15);
    }
    linkInfo = AOSS_MALLOC(sizeof(Ov03AossLink));
    if (linkInfo == NULL) {
        FAIL(15);
    }
    AOSS_Memset(linkInfo, 0, sizeof(Ov03AossLink));
    for (i = 0; i < scan.count; i++) {
        r = AOSSi_WLANConnect(&target, linkInfo);
        if (r == -1) {
            FAIL(15);
        }
        if (r == 0) {
            if (r != 0 || linkInfo->connected == 1) {
                break;
            }
        }
        AOSSi_Sleep(scan.time);
    }
    if (i == scan.count) {
        FAIL(15);
    }
    if (AOSS_SetIPAddr(AOSS_CLIENT_ADDR, 0xffffff00, AOSS_CLIENT_ADDR) != 0) {
        aoss_set_error(0xc);
        FAIL(15);
    }
    aoss_release();
    MakeSendSeqID(3, ids[0], info->macAddress);
    s_sFd = AOSS_Socket(2, 2, 0);
    if (s_sFd < 0) {
        FAIL(15);
    }
    if (AOSS_Setsockopt(s_sFd, 0xffff, 1, &option, 4) < 0) {
        aoss_set_error(0xb);
        FAIL(15);
    }
    AOSS_Memset(&addr, 0, sizeof(addr));
    addr.family = 2;
    addr.addr = AOSS_Htonl(AOSS_CLIENT_ADDR);
    addr.port = AOSS_Htons(AOSS_PORT);
    if (AOSS_Bind(s_sFd, &addr, 8) < 0) {
        FAIL(15);
    }
    for (;;) {
        packet = s_buf;
        AOSS_Memset(&endpoints, 0, sizeof(endpoints));
        endpoints.client = AOSS_CLIENT_ADDR;
        endpoints.router = AOSS_ROUTER_ADDR;
        for (;;) {
            if (state == STAGE_SECURITY && gData.reconnected != 1) {
                /* once more with an address of the subnet that the hello named */
                if (s_sFd != -1) {
                    AOSS_Close(s_sFd);
                }
                s_sFd = -1;
                if (AOSS_Disconnect() != 0) {
                    FAIL(15);
                }
                bssList = AOSS_MALLOC(sizeof(Ov03AossApList));
                if (bssList == NULL) {
                    FAIL(15);
                }
                for (;;) {
                    if (bssList != NULL) {
                        AOSS_FREE(bssList);
                        bssList = NULL;
                    }
                    scanResult = AOSSi_WLANGetBSSList(&bssList);
                    if (scanResult == -1) {
                        FAIL(15);
                    }
                    r = checkAP(bssList);
                    if (r == SCAN_SEVERAL) {
                        FAIL(2);
                    }
                    if (r == SCAN_ONE) {
                        break;
                    }
                    if (i >= scan.count) {
                        FAIL(1);
                    }
                    AOSSi_Sleep(scan.time);
                    i++;
                }
                if (scanResult == -1) {
                    FAIL(15);
                }
                linkInfo = AOSS_MALLOC(sizeof(Ov03AossLink));
                if (linkInfo == NULL) {
                    FAIL(15);
                }
                AOSS_Memset(linkInfo, 0, sizeof(Ov03AossLink));
                for (i = 0; i < scan.count; i++) {
                    r = AOSSi_WLANConnect(&target, linkInfo);
                    if (r == -1) {
                        FAIL(15);
                    }
                    if (r == 0) {
                        if (r != 0 || linkInfo->connected == 1) {
                            break;
                        }
                    }
                    AOSSi_Sleep(scan.time);
                }
                if (i == scan.count) {
                    FAIL(15);
                }
                ip = aoss_IP_sta(gData.addr, gData.netmask);
                if (AOSS_SetIPAddr(ip, gData.netmask, ip) != 0) {
                    aoss_set_error(0xc);
                    FAIL(15);
                }
                gData.reconnected = 1;
                aoss_release();
                s_sFd = AOSS_Socket(2, 2, 0);
                if (s_sFd < 0) {
                    FAIL(15);
                }
                if (AOSS_Setsockopt(s_sFd, 0xffff, 1, &option, 4) < 0) {
                    aoss_set_error(0xb);
                    FAIL(15);
                }
                AOSS_Memset(&addr, 0, sizeof(addr));
                addr.family = 2;
                addr.addr = AOSS_Htonl(ip);
                addr.port = AOSS_Htons(AOSS_PORT);
                if (AOSS_Bind(s_sFd, &addr, 8) < 0) {
                    FAIL(15);
                }
            }
            if (SendMessage(state, &endpoints, ids[0], s_sFd) == -1) {
                aoss_set_error(state + 0x1000);
                FAIL(15);
            }
            AOSS_Memset(packet, 0, sizeof(Packet));
            AOSS_FD_ZERO(&fds);
            AOSS_FD_SET(s_sFd, &fds);
            tv.sec = timeout / 1000;
            tv.usec = timeout % 1000 * 1000;
            if (AOSS_Select(s_sFd + 1, &fds, NULL, NULL, &tv) > 0) {
                break;
            }
            errors++;
            if (errors > send.count) {
                if (state == STAGE_HELLO) {
                    aoss_set_error(0xf);
                } else if (state == STAGE_SECURITY) {
                    aoss_set_error(0x10);
                } else {
                    aoss_set_error(0x11);
                }
                result = -1;
                goto end;
            }
            AOSSi_Sleep(send.time);
        }
        fromLength = 8;
        r = AOSS_Recvfrom(s_sFd, packet->data, AOSS_PACKET_SIZE, 0, &from, &fromLength);
        packet->sock = s_sFd;
        packet->length = AOSS_Ntohs(r);
        newState = RecvMessage(state, packet, &errors, ids[0], s_sFd);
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
                if (s_sFd != -1) {
                    AOSS_Close(s_sFd);
                }
                s_sFd = -1;
                if (AOSS_Disconnect() != 0) {
                    FAIL(15);
                }
                i = 0;
                AOSS_StatusExclusion(4);
                for (;;) {
                    if (bssList != NULL) {
                        AOSS_FREE(bssList);
                        bssList = NULL;
                    }
                    if (AOSSi_WLANGetBSSList(&bssList) == -1) {
                        FAIL(15);
                    }
                    r = checkAP(bssList);
                    if (r == SCAN_SEVERAL) {
                        FAIL(2);
                    }
                    if (r == SCAN_ONE) {
                        break;
                    }
                    if (i >= scan.count) {
                        FAIL(1);
                    }
                    AOSSi_Sleep(scan.time);
                    i++;
                }
                linkInfo = AOSS_MALLOC(sizeof(Ov03AossLink));
                if (linkInfo == NULL) {
                    FAIL(15);
                }
                AOSS_Memset(linkInfo, 0, sizeof(Ov03AossLink));
                for (i = 0; i < scan.count; i++) {
                    r = AOSSi_WLANConnect(&target, linkInfo);
                    if (r == -1) {
                        FAIL(15);
                    }
                    if (r == 0) {
                        if (r != 0 || linkInfo->connected == 1) {
                            break;
                        }
                    }
                    AOSSi_Sleep(scan.time);
                }
                if (i == scan.count) {
                    FAIL(15);
                }
                if (AOSS_SetIPAddr(ip, gData.netmask, ip) != 0) {
                    aoss_set_error(0xc);
                    FAIL(15);
                }
                aoss_release();
                s_sFd = AOSS_Socket(2, 2, 0);
                if (s_sFd < 0) {
                    FAIL(15);
                }
                if (AOSS_Setsockopt(s_sFd, 0xffff, 1, &option, 4) < 0) {
                    aoss_set_error(0xb);
                    FAIL(15);
                }
                AOSS_Memset(&addr, 0, sizeof(addr));
                addr.family = 2;
                addr.addr = AOSS_Htonl(ip);
                addr.port = AOSS_Htons(AOSS_PORT);
                if (AOSS_Bind(s_sFd, &addr, 8) < 0) {
                    FAIL(15);
                }
            }
            state = newState;
            continue;
        }
        state = newState;
        if (errors > send.count) {
            if (state == STAGE_HELLO) {
                aoss_set_error(0xf);
            } else if (state == STAGE_SECURITY) {
                aoss_set_error(0x10);
            } else {
                aoss_set_error(0x11);
            }
            result = -1;
            break;
        }
        AOSSi_Sleep(send.time);
    }
end:
    if (s_sFd != -1) {
        AOSS_Close(s_sFd);
    }
    s_sFd = -1;
    if (AOSS_Disconnect() != 0) {
        FAIL(15);
    }
    if (result != 0) {
        u8 code;

        switch (aoss_get_error()) {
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
    if (AOSS_seq_data_copy(info) != 0) {
        FAIL(6);
    }
    return 0;
}

/* 0x022297D0 aoss_IP_sta: the next address of the subnet, or its first one behind the last */
u32 aoss_IP_sta(u32 addr, u32 netmask)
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
void aoss_release(void)
{
    if (linkInfo != NULL) {
        AOSS_FREE(linkInfo);
        linkInfo = NULL;
    }
    if (bssList != NULL) {
        AOSS_FREE(bssList);
        bssList = NULL;
    }
}

/* 0x02229744 aoss_data_init */
void aoss_data_init(AossInfo *info)
{
    AOSS_Memset(gSeqID, 0, 8);
    gError = 1;
    AOSS_Memset(&gData, 0, sizeof(gData));
    gData.data = info->product.productName;
    gData.length = info->product.dataLength;
    gData.wanted = info->supportSecurity & 0xf;
    gData.version = info->product.dataType;
    gData.found = 0;
    gData.addr = AOSS_ROUTER_ADDR;
    gData.reconnected = 0;
}

/* 0x02229738 aoss_set_error */
void aoss_set_error(s32 error)
{
    gError = error;
}

/* 0x0222972C aoss_get_error */
s32 aoss_get_error(void)
{
    return gError;
}

/* 0x0222951C AOSS_seq_data_copy: gives the caller the keys, if they are text; 0 = done */
s32 AOSS_seq_data_copy(AossInfo *info)
{
    Keys *keys = &info->keys;
    WepSettings *wep40 = &SecurityInfo[0].wep40;
    WepSettings *wep104 = &SecurityInfo[0].wep104;
    WpaSettings *tkip = &SecurityInfo[0].tkip;
    WpaSettings *aes = &SecurityInfo[0].aes;

    if (keys == NULL) {
        return -1;
    }
    info->supportSecurity = gData.wanted & gData.found;
    AOSS_Memset(keys, 0, sizeof(Keys));
    if (info->supportSecurity & TYPE_WEP40) {
        AOSS_Memcpy(keys->wep40Key[0], wep40->keys[0], wep40->keyLength);
        AOSS_Memcpy(keys->wep40Key[1], wep40->keys[1], wep40->keyLength);
        AOSS_Memcpy(keys->wep40Key[2], wep40->keys[2], wep40->keyLength);
        AOSS_Memcpy(keys->wep40Key[3], wep40->keys[3], wep40->keyLength);
        if (aoss_check_str((u8 *)wep40->ssid, AOSS_Strlen(wep40->ssid)) != 0) {
            goto fail;
        }
        AOSS_Memcpy(keys->wep40Ssid, wep40->ssid, AOSS_Strlen(wep40->ssid));
    }
    if (info->supportSecurity & TYPE_WEP104) {
        AOSS_Memcpy(keys->wep104Key[0], wep104->keys[0], wep104->keyLength);
        AOSS_Memcpy(keys->wep104Key[1], wep104->keys[1], wep104->keyLength);
        AOSS_Memcpy(keys->wep104Key[2], wep104->keys[2], wep104->keyLength);
        AOSS_Memcpy(keys->wep104Key[3], wep104->keys[3], wep104->keyLength);
        if (aoss_check_str((u8 *)wep104->ssid, AOSS_Strlen(wep104->ssid)) != 0) {
            goto fail;
        }
        AOSS_Memcpy(keys->wep104Ssid, wep104->ssid, AOSS_Strlen(wep104->ssid));
    }
    if (info->supportSecurity & TYPE_TKIP) {
        if (aoss_check_str(tkip->key, tkip->keyLength - 1) != 0) {
            goto fail;
        }
        AOSS_Memcpy(keys->tkipKey, tkip->key, tkip->keyLength);
        if (aoss_check_str((u8 *)tkip->ssid, AOSS_Strlen(tkip->ssid)) != 0) {
            goto fail;
        }
        AOSS_Memcpy(keys->tkipSsid, tkip->ssid, AOSS_Strlen(tkip->ssid));
    }
    if (info->supportSecurity & TYPE_AES) {
        if (aoss_check_str(aes->key, aes->keyLength - 1) != 0) {
            goto fail;
        }
        AOSS_Memcpy(keys->aesKey, aes->key, aes->keyLength);
        if (aoss_check_str((u8 *)aes->ssid, AOSS_Strlen(aes->ssid)) != 0) {
            goto fail;
        }
        AOSS_Memcpy(keys->aesSsid, aes->ssid, AOSS_Strlen(aes->ssid));
    }
    info->result = 0;
    return 0;

fail:
    AOSS_Memset(keys, 0, sizeof(Keys));
    return -1;
}

/* 0x022294F8 aoss_check_str: 0 = only characters from 0x20 to 0x7f */
s32 aoss_check_str(const u8 *text, s32 length)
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
s32 checkAP(const Ov03AossApList *list)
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
            if (list->aps[i].ssidLength == AOSS_Strlen(AOSS_SSID)) {
                if (AOSS_Memcmp(list->aps[i].ssid, (u8 *)AOSS_SSID, AOSS_Strlen(AOSS_SSID)) == 0) {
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
s32 AOSS_set_APInfo(Ov03AossTarget *target)
{
    target->ssidLength = AOSS_Strlen(AOSS_SSID);
    AOSS_Memcpy(target->ssid, AOSS_SSID, target->ssidLength);
    target->authAlgo = 1;
    target->keyLength = AOSS_Strlen(AOSS_KEY);
    if (target->keyLength > 13) {
        return -1;
    }
    AOSS_Memcpy(target->key, AOSS_KEY, target->keyLength);
    return 0;
}

/* 0x022293EC MakeSendSeqID: ids of 8 bytes, this console's address and a random number */
void MakeSendSeqID(s32 count, u8 *ids, const u8 *mac)
{
    s32 i;

    for (i = 0; i < count; i++) {
        AOSS_Memcpy(ids, mac, 6);
        *(u16 *)(ids + 6) = AOSS_Rand();
        *(u16 *)(ids + 6) = AOSS_Htons(*(u16 *)(ids + 6));
        ids += 8;
    }
}

/* 0x022293B4 AOSS_StatusExclusion: tells a new mode; -1 = forget the last one */
s32 AOSS_StatusExclusion(s32 mode)
{
    if (mode == -1) {
        aoss_before = mode;
        return 0;
    }
    if (aoss_before != mode) {
        aoss_before = mode;
        return AOSSi_Status(mode);
    }
    return 0;
}

/* 0x022292F8 RecvMessage: the new state */
s32 RecvMessage(s32 state, Packet *packet, s32 *errors, const u8 *ids, s32 sock)
{
    Header *header = (Header *)packet->data;

    if (AOSS_Ntohs(header->version) < 1) {
        (*errors)++;
        return state;
    }
    if (header->protocol != AOSS_PROTOCOL) {
        (*errors)++;
        return state;
    }
    if (DecodePacket(packet->data) > 0) {
        (*errors)++;
        return state;
    }
    switch (AOSS_Ntohs(header->command)) {
    case 0x1010:
        state = AstsSetInitRes(state, packet, errors, ids);
        break;
    case 0x2010:
        state = AstsSetSecureRes(state, packet, errors, ids);
        break;
    case 0x3010:
        state = AstsRestartRes(state, packet, errors, ids);
        break;
    }
    return state;
}

/* 0x022291E8 AstsSetInitRes */
s32 AstsSetInitRes(s32 state, Packet *packet, s32 *errors, const u8 *ids)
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
    if (CheckRecvSeqID(ids, header->id) < 0) {
        (*errors)++;
        return state;
    }
    if (AOSS_Ntohs(record->length) == 0) {
        (*errors)++;
        return state;
    }
    if (record->type == RECORD_STATUS) {
        s32 *status = &record->payload.status; /* the ROM keeps this address in a register (02229246) */

        if (AOSS_Ntohl(*status) == -2) {
            aoss_set_error(0x14);
        } else if (AOSS_Ntohl(*status) == -3) {
            aoss_set_error(0x15);
        } else {
            aoss_set_error(0x18);
        }
        return -1;
    }
    if (record->type != RECORD_HELLO) {
        (*errors)++;
        return state;
    }
    result = GetProductInfo(record->payload.items, (Hello *)ProductInfo[0]);
    if (result < 0) {
        if (result == -2) {
            aoss_set_error(0x16);
            return -1;
        }
        (*errors)++;
        return state;
    }
    SecurityType = GetSecurityType(AOSS_Ntohs(header->cryptType));
    *errors = 0;
    return STAGE_SECURITY;
}

/* 0x022290E0 AstsSetSecureRes */
s32 AstsSetSecureRes(s32 state, Packet *packet, s32 *errors, const u8 *ids)
{
    Record *record;
    Header *header;

    if (state != STAGE_SECURITY) {
        (*errors)++;
        return state;
    }
    header = (Header *)packet->data;
    record = (Record *)(packet->data + sizeof(Header));
    if (CheckRecvSeqID(ids + 8, header->id) < 0) {
        (*errors)++;
        return state;
    }
    if (AOSS_Ntohs(record->length) == 0) {
        (*errors)++;
        return state;
    }
    if (record->type == RECORD_STATUS) {
        if (AOSS_Ntohl(record->payload.status) == -2) {
            aoss_set_error(0x14);
        } else if (AOSS_Ntohl(record->payload.status) == -3) {
            aoss_set_error(0x15);
        } else {
            aoss_set_error(0x18);
        }
        return -1;
    }
    AOSS_Memset(SecurityInfo, 0, sizeof(SecurityInfo));
    if (GetSecurityData(0, (u8 *)record, AOSS_Ntohs(header->size), SecurityInfo, ProductInfo) < 0) {
        (*errors)++;
        return state;
    }
    if ((gData.found & gData.wanted) == 0) {
        return state;
    }
    *errors = 0;
    return STAGE_END;
}

/* 0x0222901C AstsRestartRes */
s32 AstsRestartRes(s32 state, Packet *packet, s32 *errors, const u8 *ids)
{
    Record *record;
    Header *header;

    if (state != STAGE_END) {
        (*errors)++;
        return state;
    }
    record = (Record *)(packet->data + sizeof(Header));
    header = (Header *)packet->data;
    if (CheckRecvSeqID(ids + 16, header->id) < 0) {
        (*errors)++;
        return state;
    }
    if (record->type != RECORD_STATUS) {
        (*errors)++;
        return state;
    }
    if (AOSS_Ntohs(record->length) == 0) {
        (*errors)++;
        return state;
    }
    if (AOSS_Ntohl(record->payload.status) == 0) {
        return STATE_DONE;
    }
    if (AOSS_Ntohl(record->payload.status) == -2) {
        aoss_set_error(0x14);
        return -1;
    }
    if (AOSS_Ntohl(record->payload.status) == -3) {
        aoss_set_error(0x15);
        return -1;
    }
    aoss_set_error(0x18);
    return -1;
}

/* 0x02228F0C DecodePacket: checks the id of a message and decrypts its body; 0 = fit, above 0 = ignore the message */
s32 DecodePacket(u8 *data)
{
    CryptBody *body = (CryptBody *)(data + sizeof(Header));
    Header *header = (Header *)data;
    s32 length;
    u8 *buffer;
    u8 id[8];
    s32 result;

    AOSS_Memcpy(id, header->id, 8);
    if (CryptSeqNo(id, 8, AOSS_KEY, AOSS_Strlen(AOSS_KEY)) == -1) {
        aoss_set_error(2);
        return -100;
    }
    result = CheckSeqID(AOSS_Ntohs(header->command), id);
    if (result != 0) {
        return result;
    }
    if (AOSS_Ntohs(header->command) == 0x1000) {
        AOSS_Memcpy(gSeqID, id, 8);
    }
    if ((AOSS_Ntohs(header->cryptType) & 0xf) == 0) {
        return 0;
    }
    length = AOSS_Ntohs(body->size);
    buffer = AOSS_MALLOC(length);
    if (buffer == NULL) {
        aoss_set_error(2);
        return 100;
    }
    if (DecodeRC4(body->data, buffer, length, header->checksum, body->iv, gSeqID, 8) < 0) {
        AOSS_FREE(buffer);
        if (aoss_get_error() == 2) {
            return 100;
        }
        return 200;
    }
    AOSS_Memcpy(body, buffer, length);
    header->size = AOSS_Htons(length);
    AOSS_FREE(buffer);
    return 0;
}

/* 0x02228EC4 CheckSeqID: 0 = from the access point we talk to, 1 = from another one, 2 = there is none yet */
s32 CheckSeqID(s32 command, const u8 *id)
{
    s32 result = 0;
    s32 i = 0;
    s32 known = 0;

    for (i = 0; i < 6; i++) {
        if (gSeqID[i] != 0) {
            known = 1;
            break;
        }
    }
    if (known != 0) {
        if (AOSS_Memcmp(gSeqID, id, 6) != 0) {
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
s32 CheckRecvSeqID(const u8 *expected, u8 *received)
{
    s32 result = 0;
    s32 sent;
    s32 answered;

    CryptSeqNo(received, 8, AOSS_KEY, AOSS_Strlen(AOSS_KEY));
    if (AOSS_Memcmp(expected, received, 6) != 0) {
        result = -1;
    } else {
        sent = AOSS_Ntohs(*(u16 *)(expected + 6));
        answered = AOSS_Ntohs(*(u16 *)(received + 6));
        if (sent + 1 != answered) {
            result = -2;
        }
    }
    return result;
}

/* 0x02228D98 GetProductInfo: 0 = all items read */
s32 GetProductInfo(const Item *items, Hello *hello)
{
    const Item *item;
    s32 length;

    AOSS_Memset(hello, 0, sizeof(Hello));
    item = items;
    while (1) {
        length = AOSS_Ntohs(item->length);
        if (length <= 0) {
            return -1;
        }
        switch (item->type) {
        case 0:
            AOSS_Memcpy(hello->name, item->data, length);
            break;
        case 1:
            AOSS_Memcpy(hello->info, item->data, length);
            break;
        case 2:
            AOSS_Memcpy(hello->extra, item->data, length);
            break;
        case 3:
        case 4: {
            s32 value = AOSS_Ntohs(item->data[0]);

            if (value <= 0) {
                return -2;
            }
            break;
        }
        case 5:
            gData.addr = AOSS_Ntohl(aoss_get_bin(item->data, length));
            break;
        case 6:
            gData.netmask = AOSS_Ntohl(aoss_get_bin(item->data, length));
            break;
        default:
            return -1;
        }
        if (item->next == 0) {
            break;
        }
        item = (const Item *)((const u8 *)items + AOSS_Ntohs(item->next));
    }
    return 0;
}

/* 0x02228D74 aoss_get_bin: the bytes as a little endian number */
u32 aoss_get_bin(const u8 *data, s32 length)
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
s32 GetWEPData(const Record *record, WepSettings *settings)
{
    const Item *item = record->payload.secure.items;
    u32 length;

    while (1) {
        length = AOSS_Ntohs(item->length);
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
            AOSS_Memcpy(settings->keys[0], item->data, length);
            settings->keyLength = length;
            break;
        case 0x11:
        case 0x21:
            AOSS_Memcpy(settings->keys[1], item->data, length);
            settings->keyLength = length;
            break;
        case 0x12:
        case 0x22:
            AOSS_Memcpy(settings->keys[2], item->data, length);
            settings->keyLength = length;
            break;
        case 0x13:
        case 0x23:
            AOSS_Memcpy(settings->keys[3], item->data, length);
            settings->keyLength = length;
            break;
        case 0x15:
        case 0x25:
            if (length != 0 && item->data[length - 1] != 0) {
                return -1;
            }
            AOSS_Memcpy(settings->ssid, item->data, length);
            break;
        default:
            return -1;
        }
        if (item->next == 0) {
            break;
        }
        item = (const Item *)((const u8 *)record->payload.secure.items + AOSS_Ntohs(item->next));
    }
    return 0;
}

/* 0x02228B40 GetWPAData: 0 = all items read */
s32 GetWPAData(const Record *record, WpaSettings *settings)
{
    const Item *item = record->payload.secure.items;
    u32 length;

    while (1) {
        length = AOSS_Ntohs(item->length);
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
            AOSS_Memcpy(settings->key, item->data, length);
            settings->keyLength = length;
            break;
        case 0x35:
        case 0x45:
            if (length != 0 && item->data[length - 1] != 0) {
                return -1;
            }
            AOSS_Memcpy(settings->ssid, item->data, length);
            break;
        default:
            return -1;
        }
        if (item->next == 0) {
            break;
        }
        item = (const Item *)((const u8 *)record->payload.secure.items + AOSS_Ntohs(item->next));
    }
    return 0;
}

/* 0x02228AFC GetBssidData */
s32 GetBssidData(const Record *record, u8 *key)
{
    const Item *item = record->payload.secure.items;
    s32 length = AOSS_Ntohs(item->length);

    if (length <= 0) {
        return -1;
    }
    if (item->type != 0x70) {
        return -1;
    }
    AOSS_Memcpy(key, item->data, length);
    return 0;
}

/* 0x022289D8 GetSecurityData: reads the settings of a slot out of the records of a message; 0 = done */
s32 GetSecurityData(s32 slot, const u8 *data, s32 length, Settings *settings, u8 (*session)[0x80])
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
        if (record->type == AttrNo[slot]) {
            break;
        }
        step = AOSS_Ntohs(record->length) + 4;
        data += step;
        length -= step;
        if (length <= 0) {
            return -4;
        }
    }
    data += 4;
    size = AOSS_Ntohs(record->length);
    do {
        switch (((const Record *)data)->type) {
        case RECORD_WEP40:
            result = GetWEPData((const Record *)data, &settings[slot].wep40);
            found |= TYPE_WEP40;
            break;
        case RECORD_WEP104:
            result = GetWEPData((const Record *)data, &settings[slot].wep104);
            found |= TYPE_WEP104;
            break;
        case RECORD_TKIP:
            result = GetWPAData((const Record *)data, &settings[slot].tkip);
            found |= TYPE_TKIP;
            break;
        case RECORD_AES:
            result = GetWPAData((const Record *)data, &settings[slot].aes);
            found |= TYPE_AES;
            break;
        case RECORD_BSSID:
            result = GetBssidData((const Record *)data, session[slot + 3]);
            break;
        default:
            result = -3;
            break;
        }
        if (result != 0) {
            return result;
        }
        step = AOSS_Ntohs(((const Record *)data)->length) + 4;
        data += step;
        size -= step;
    } while (size > 0);
    gData.found |= found;
    return 0;
}

/* 0x022289C8 GetSecurityType: whether the access point wants encrypted packets */
s32 GetSecurityType(s32 flags)
{
    s32 result = 0;

    if ((flags & 0x10) != 0) {
        result = 1;
    }
    return result;
}

/* 0x02228964 SendMessage */
s32 SendMessage(s32 stage, const Endpoints *endpoints, const u8 *ids, s32 sock)
{
    switch (stage) {
    case STAGE_HELLO:
        AOSS_StatusExclusion(2);
        return AstsSetInitReq(endpoints, ids, sock);
    case STAGE_SECURITY:
        AOSS_StatusExclusion(3);
        return AstsSetSecureReq(endpoints, ids, sock);
    case STAGE_END:
        AOSS_StatusExclusion(5);
        return AstsRestartReq(endpoints, ids, sock);
    }
    return -1;
}

/* 0x0222880C AstsSetInitReq */
s32 AstsSetInitReq(const Endpoints *endpoints, const u8 *ids, s32 sock)
{
    s8 checksum = 0;
    s16 length = 0;
    s16 flags = 0;
    u8 id[8];
    Header *header = (Header *)s_buf;
    u8 *body;
    u8 *payload;

    AOSS_Memset(header, 0, AOSS_PACKET_SIZE);
    body = AOSS_MALLOC(0x210);
    if (body == NULL) {
        aoss_set_error(2);
        return -1;
    }
    AOSS_Memset(body, 0, 0x210);
    payload = (u8 *)(header + 1);
    AOSS_Memcpy(gSeqID, ids, 8);
    AOSS_Memcpy(id, gSeqID, 8);
    length = SetStaData(body + 4);
    if (length < 0) {
        aoss_set_error(3);
        if (body != NULL) {
            AOSS_FREE(body);
        }
        return -1;
    }
    body[0] = 0;
    *(u16 *)(body + 2) = AOSS_Htons(length);
    length += 4;
    PacketDataSet(0, payload, body, &length, &flags, &checksum);
    flags |= 0x10;
    if (CryptSeqNo(id, 8, AOSS_KEY, sizeof(AOSS_KEY)) != 0) {
        aoss_set_error(2);
        if (body != NULL) {
            AOSS_FREE(body);
        }
        return -1;
    }
    SetPacketHeader(header, 0x1000, length, flags, checksum, AOSS_PROTOCOL, id);
    length += sizeof(Header);
    SendPacketUDP(header, length, AOSS_TO_ALL, sock);
    if (body != NULL) {
        AOSS_FREE(body);
    }
    return 0;
}

/* 0x02228718 AstsSetSecureReq */
s32 AstsSetSecureReq(const Endpoints *endpoints, const u8 *ids, s32 sock)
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
    Header *header = (Header *)s_buf;

    AOSS_Memset(&record, 0, sizeof(record));
    AOSS_Memset(header, 0, AOSS_PACKET_SIZE);
    record.type = RECORD_SECURITY;
    record.reserved = 0;
    record.length = AOSS_Htons(4);
    record.wanted = gData.wanted;
    record.wanted = AOSS_Htonl(record.wanted);
    length = sizeof(record);
    PacketDataSet(SecurityType, (u8 *)(header + 1), (u8 *)&record, &length, &flags, &checksum);
    AOSS_Memcpy(id, ids + 8, 8);
    if (CryptSeqNo(id, 8, AOSS_KEY, sizeof(AOSS_KEY)) != 0) {
        aoss_set_error(2);
        return -1;
    }
    SetPacketHeader(header, 0x2000, length, flags, checksum, AOSS_PROTOCOL, id);
    length += sizeof(Header);
    SendPacketUDP(header, length, 0, sock);
    return 0;
}

/* 0x022286A8 AstsRestartReq */
s32 AstsRestartReq(const Endpoints *endpoints, const u8 *ids, s32 sock)
{
    Header *header = (Header *)s_buf;
    u8 id[8];

    AOSS_Memset(header, 0, AOSS_PACKET_SIZE);
    AOSS_Memcpy(id, ids + 16, 8);
    CryptSeqNo(id, 8, AOSS_KEY, AOSS_Strlen(AOSS_KEY));
    SetPacketHeader(header, 0x3000, 0, 0, 0, AOSS_PROTOCOL, id);
    SendPacketUDP(header, sizeof(Header), 0, sock);
    return 0;
}

/* 0x0222861C SetStaData: the body of the hello, the caller's text and the item 0x60 with 14; returns its length */
s16 SetStaData(u8 *buffer)
{
    Item *first = (Item *)buffer;
    Item *second;
    s16 length;
    s16 total;
    s16 offset;
    u32 value;

    total = 0;
    first->type = gData.version;
    first->reserved = 1;
    length = gData.length;
    AOSS_Memcpy(first->data, gData.data, length);
    first->length = AOSS_Htons(length);
    offset = ((s16)(length + 6) + 1) / 2 * 2;
    first->next = AOSS_Htons(offset);
    total += offset;
    second = (Item *)(buffer + offset);
    second->type = 0x60;
    second->reserved = 0;
    second->next = AOSS_Htons(0);
    value = AOSS_Htonl(14);
    AOSS_Memcpy(second->data, &value, 4);
    second->length = AOSS_Htons(4);
    total += 10;
    return total;
}

/* 0x022285C0 PacketDataSet */
void PacketDataSet(s32 encrypt, u8 *dst, const u8 *src, s16 *length, s16 *flags, s8 *checksum)
{
    if (encrypt == 1) {
        *flags = 1;
        EncodeRC4(src, dst + 4, *length, (u8 *)checksum, dst + 2, gSeqID, 8);
        *(u16 *)dst = AOSS_Htons(*length);
        *length = *length + 4;
    } else {
        AOSS_Memcpy(dst, src, *length);
    }
}

/* 0x02228560 SetPacketHeader */
void SetPacketHeader(Header *header, s32 command, s32 length, s32 flags, s8 checksum, s8 protocol, const u8 *id)
{
    header->version = AOSS_Htons(1);
    header->unused2 = 0;
    header->unused4 = 0;
    header->command = AOSS_Htons(command);
    header->type = 0;
    header->size = AOSS_Htons(length);
    header->cryptType = AOSS_Htons(flags);
    header->checksum = checksum;
    header->protocol = protocol;
    AOSS_Memcpy(header->id, id, 8);
}

/* 0x022284F8 SendPacketUDP: to everyone as long as there is no address of the access point's subnet */
s32 SendPacketUDP(const void *buffer, s32 length, s32 toAll, s32 sock)
{
    Ov03SockAddr to;

    AOSS_Memset(&to, 0, sizeof(to));
    to.family = 2;
    to.port = AOSS_Htons(AOSS_PORT);
    to.addr = AOSS_Htonl(gData.addr);
    if (toAll == AOSS_TO_ALL || gData.reconnected == 0) {
        to.addr = -1;
    }
    return AOSS_Sendto(sock, buffer, length, 0, &to, 8);
}

/* 0x02228474 EncodeRC4 */
s32 EncodeRC4(const u8 *in, u8 *out, u32 length, u8 *checksum, u8 *iv, const u8 *key, u32 keyLength)
{
    Rc4 rc4;
    u16 number;

    *checksum = aoss_crc(in, length);
    rc4.s = AOSS_MALLOC(length);
    if (rc4.s == NULL) {
        return -1;
    }
    number = AOSS_Rand();
    AOSS_Memcpy(iv, &number, 2);
    AOSS_Memcpy(TANE.iv, iv, 2);
    AOSS_Memcpy(TANE.key, key, keyLength);
    RC4init(&rc4, TANE.iv, keyLength + 2, length);
    RC4encrypt(&rc4, out, in, length);
    AOSS_FREE(rc4.s);
    return 0;
}

/* 0x022283E0 DecodeRC4: 0 = the checksum fits */
s32 DecodeRC4(const u8 *in, u8 *out, u32 length, u8 checksum, const u8 *iv, const u8 *key, u32 keyLength)
{
    Rc4 rc4;
    u8 actual;

    rc4.s = AOSS_MALLOC(length);
    if (rc4.s == NULL) {
        aoss_set_error(2);
        return -1;
    }
    AOSS_Memcpy(TANE.iv, iv, 2);
    AOSS_Memcpy(TANE.key, key, keyLength);
    RC4init(&rc4, TANE.iv, keyLength + 2, length);
    RC4encrypt(&rc4, out, in, length);
    actual = aoss_crc(out, length);
    if (actual != checksum) {
        aoss_set_error(0x12);
        AOSS_FREE(rc4.s);
        return -1;
    }
    AOSS_FREE(rc4.s);
    return 0;
}

/* 0x02228374 RC4init: RC4 with a state of n bytes instead of 256 */
void RC4init(Rc4 *rc4, const u8 *key, u32 keyLength, u32 n)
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
void RC4encrypt(Rc4 *rc4, u8 *out, const u8 *in, u32 length)
{
    u32 i;

    for (i = 0; i < length; i++) {
        u8 key = arcfour_byte(rc4);

        out[i] = key ^ in[i];
    }
}

/* 0x022282FC arcfour_byte */
u32 arcfour_byte(Rc4 *rc4)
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
u8 aoss_crc(const u8 *data, s32 length)
{
    return update_crc(-1, data, length, 0, crc_table) ^ -1;
}

/* 0x02228290 update_crc */
u32 update_crc(u32 crc, const u8 *data, s32 length, s32 ready, u32 *table)
{
    s32 i;

    if (ready == 0) {
        make_crc_table(ready, table);
    }
    for (i = 0; i < length; i++) {
        crc = (crc >> 8) ^ table[(crc ^ data[i]) & 0xff];
    }
    return crc;
}

/* 0x02228254 make_crc_table */
void make_crc_table(s32 ready, u32 *table)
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
s32 CryptSeqNo(u8 *block, s32 length, const char *key, s32 keyLength)
{
    char *mask = AOSS_MALLOC(length / 2);
    u8 *work;
    s32 round;

    if (mask == NULL) {
        return -1;
    }
    work = AOSS_MALLOC(length);
    if (work == NULL) {
        AOSS_FREE(mask);
        return -1;
    }
    for (round = 0; round < 2; round++) {
        MakeKey(round, mask, length, key, keyLength);
        AddKey(mask, block, length);
        Rotate(block, length, work);
    }
    AOSS_FREE(mask);
    AOSS_FREE(work);
    return 0;
}

/* 0x0222817C MakeKey */
void MakeKey(s32 round, char *out, s32 length, const char *key, s32 keyLength)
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
void AddKey(const char *mask, u8 *block, s32 length)
{
    s32 half = length / 2;
    s32 i;

    for (i = 0; i < half; i++) {
        block[half + i] ^= mask[i];
    }
}

/* 0x02228114 Rotate: exchanges the halves */
void Rotate(u8 *block, s32 length, u8 *work)
{
    s32 half = length / 2;

    AOSS_Memcpy(work, block + half, half);
    AOSS_Memcpy(work + half, block, half);
    AOSS_Memcpy(block, work, length);
}

/* 0x022280F0 Alloc, for the socket library */
void *aoss_Alloc(u32 name, s32 size)
{
    if (size > 0) {
        return aosslink_AOSSi_Alloc(size);
    }
    return NULL;
}

/* 0x022280D8 Free */
void aoss_Free(u32 name, void *p, s32 size)
{
    AOSSi_Free(p);
}

/* 0x02228074 AOSS_SetIPAddr: starts the socket library with a fixed address */
s32 AOSS_SetIPAddr(u32 addr, u32 netmask, u32 router)
{
    soconfig.addr = AOSS_Htonl(addr);
    soconfig.netmask = AOSS_Htonl(netmask);
    soconfig.router = AOSS_Htonl(router);
    if (SOC_Startup(&soconfig) < 0) {
        return -1;
    }
    if (CPSMyIp == 0) {
        do {
            OS_Sleep(100);
        } while (CPSMyIp == 0);
    }
    return 0;
}

/* 0x02228048 AOSS_Disconnect */
s32 AOSS_Disconnect(void)
{
    if (SOC_Cleanup() < 0) {
        return -1;
    }
    if (AOSSi_Disconnect() != 0) {
        return -1;
    }
    return 0;
}

/* 0x02228020 AOSS_Memcmp */
s32 AOSS_Memcmp(const u8 *a, const u8 *b, s32 size)
{
    s32 difference = 0;

    while (size-- > 0 && (difference = *a - *b) == 0) {
        a++;
        b++;
    }
    return difference;
}

/* 0x02228010 AOSS_Memcpy */
void AOSS_Memcpy(void *dst, const void *src, u32 size)
{
    MI_CpuCopy8(src, dst, size);
}

/* 0x02228004 AOSS_Memset */
void AOSS_Memset(void *dst, s32 value, u32 size)
{
    MI_CpuFill8(dst, value, size);
}

/* 0x02227FE8 AOSS_Recvfrom */
s32 AOSS_Recvfrom(s32 sock, void *buffer, s32 size, s32 flags, Ov03SockAddr *from, s32 *fromLength)
{
    from->len = *fromLength;
    return SOC_RecvFrom(sock, buffer, size, flags, from);
}

/* 0x02227F9C AOSS_Select: waits for one descriptor to be ready */
s32 AOSS_Select(s32 count, Ov03PollFd *readFds, void *writeFds, void *exceptFds, TimeVal *timeout)
{
    Ov03PollFd fd;
    long long ticks = 0;
    s32 part;

    fd = *readFds;
    part = timeout->sec * 33514000 / 64;
    ticks += part;
    part = timeout->usec * 33514000 / 64;
    ticks += part;
    return SOC_Poll(&fd, 1, ticks);
}

/* 0x02227F84 AOSS_Sendto */
s32 AOSS_Sendto(s32 sock, const void *buffer, s32 size, s32 flags, Ov03SockAddr *to, s32 toLength)
{
    to->len = toLength;
    return SOC_SendTo(sock, buffer, size, flags, to);
}

/* 0x02227F80 AOSS_Setsockopt: the socket library has no options. A bug of the original: the caller tests the result,
 * but nothing sets it (the ROM has only the return) */
s32 AOSS_Setsockopt(s32 sock, s32 level, s32 name, const void *value, s32 length)
{
}

/* 0x02227F78 AOSS_Socket */
s32 AOSS_Socket(s32 domain, s32 type, s32 protocol)
{
    return SOC_Socket(domain, type, protocol);
}

/* 0x02227F6C AOSS_Bind */
s32 AOSS_Bind(s32 sock, Ov03SockAddr *addr, u8 length)
{
    addr->len = length;
    return SOC_Bind(sock, addr);
}

/* 0x02227F64 AOSS_Close */
s32 AOSS_Close(s32 sock)
{
    return SOC_Close(sock);
}

/* 0x02227F2C AOSS_Htonl */
u32 AOSS_Htonl(u32 value)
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
u16 AOSS_Htons(u16 value)
{
    u32 high = (value >> 8) & 0xff;
    u32 low = (value << 8) & 0xff00;
    return high | low;
}

/* 0x02227EDC AOSS_Ntohl */
u32 AOSS_Ntohl(u32 value)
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
u16 AOSS_Ntohs(u16 value)
{
    u32 high = (value >> 8) & 0xff;
    u32 low = (value << 8) & 0xff00;
    return high | low;
}

/* 0x02227EB0 AOSS_Strlen */
s32 AOSS_Strlen(const char *text)
{
    s32 length = 0;

    while (text[length] != 0) {
        length++;
    }
    return length;
}

/* 0x02227E34 AOSS_Rand: a linear congruential generator, the time of day is the seed */
u16 AOSS_Rand(void)
{
    RtcTime time;

    if (initflg == 0) {
        u32 seed = 0;

        AOSS_Memset(&time, 0, sizeof(time));
        if (RTC_GetTime(&time) == 0) {
            seed += time.hour << 10;
            seed += time.minute << 3;
            seed += time.second;
        }
        randContext.state = seed;
        randContext.mul = 0x5d588b65;
        randContext.add = 0x269ec3;
        initflg = 1;
    }
    randContext.state = randContext.add + randContext.mul * randContext.state;
    return ((randContext.state >> 16) * 0x7fff) >> 16;
}

/* 0x02227E28 AOSS_FD_ZERO */
void AOSS_FD_ZERO(Ov03PollFd *fd)
{
    fd->fd = 0;
    fd->events = 0;
    fd->revents = 0;
}

/* 0x02227E20 AOSS_FD_SET */
void AOSS_FD_SET(s32 sock, Ov03PollFd *fd)
{
    fd->fd = sock;
    fd->events = 1;
}
