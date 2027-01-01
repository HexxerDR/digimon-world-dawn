/* atermset.c (ov03, 0x0222B2BC): the access point setup of Nintendo's DWC utility (atermset.c, ATERM's one-touch setup). A thread scans until an access
 * point opens its setup, joins it and trades a hello and a session key for the network's settings, in UDP broadcasts on port 486;
 * the messages are encrypted with AES key wrap. In the same file: a second copy of the wrapper around the WCM (apc.c) with a ring of
 * four events, Rijndael (rijndael-alg-fst.c of the reference code) and MD5 (md5c.c of RFC 1321).
 * Our own C. File border, names in the comments, struct fields and order of the variables from pokebw2, lib/dwcutil/src/atermset.c
 * (a newer version). THUMB code. Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
#include "ov03_util.h"

#define SWAP16(x) ((u16)((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00)))

/* what the wrapper around the WCM is doing (as in apc.c) */
enum {
    WCM_OFF,
    WCM_READY,
    WCM_CLEANING_UP,
    WCM_IDLE,
    WCM_STOPPING,
    WCM_SEARCHING,
    WCM_SEARCH_STARTING,
    WCM_CONNECTED,
    WCM_CONNECTING
};

/* the messages of the alarms, next to the events of the WCM */
#define ALARM_CONNECT 18
#define ALARM_SCAN 19

/* results */
enum {
    RESULT_OK = 1,
    RESULT_NO_MEMORY = -1,
    RESULT_WIRELESS = -2,
    RESULT_SCAN_TIMEOUT = -3,
    RESULT_HELLO_TIMEOUT = -4,
    RESULT_FAILED = -5,
    RESULT_TOO_MANY_APS = -6,
    RESULT_BAD_KEY = -7,
    RESULT_CANCELLED = -8,
    RESULT_NO_THREADS = -9,
    RESULT_BUSY = -10
};

/* the state that is reported */
enum { STATE_NONE, STATE_SCANNING, STATE_SCANNED, STATE_FOUND, STATE_HELLO, STATE_KEY, STATE_DONE, STATE_FAILED };

/* the steps of the thread */
enum {
    STEP_SCAN = 1,
    STEP_CONNECT,
    STEP_OPEN_SOCKET,
    STEP_WAIT_HELLO,
    STEP_SEND_HELLO,
    STEP_WAIT_SESSION_KEY,
    STEP_SEND_SETTINGS_REQUEST,
    STEP_WAIT_SETTINGS,
    STEP_SEND_END,
    STEP_WAIT_END
};

/* the items of the hello */
enum { ITEM_VERSION = 1, ITEM_MODE, ITEM_ID, ITEM_MAC, ITEM_SECURE };

/* the items of the settings */
enum {
    ITEM_SSID = 0x201,
    ITEM_SECURITY,
    ITEM_KEY_TYPE,
    ITEM_KEY_LENGTH,
    ITEM_KEY_COUNT,
    ITEM_KEY0,
    ITEM_KEY1,
    ITEM_KEY2,
    ITEM_KEY3,
    ITEM_PASSPHRASE
};

#define ATERM_PORT 486
#define PACKET_SIZE 0x800
#define SEARCH_OPTION 0x30bffe
#define CONNECT_OPTION 0x30000
#define WEP_DESC_SIZE 0x60
#define NO_DEADLINE 0xffffffff

typedef struct {
    u8 b[6];
} Mac;

typedef struct {
    s32 state;
    s32 timeout; /* milliseconds that are left, -1 = no limit */
    s32 result;
} Status;

/* the network's settings as the access point sends them */
typedef struct {
    u32 type; /* 1 = the key comes as bytes and is kept as hex digits */
    u32 length;
    u8 text[0x20];
} WepKey;

typedef struct {
    u8 pad0[0x100];
    u8 ssid[0x20]; /* 0x100 */
    u8 pad120[0xc];
    u32 security; /* 0x12c: 0 = none, 1 = WEP, 2 and 3 = passphrase */
    u32 keyCount; /* 0x130 */
    u8 pad134[0x28];
    WepKey keys[4]; /* 0x15c */
    u8 passphrase[0x48]; /* 0x1fc */
    u8 pad244[0x10];
} NetSettings;

/* the same for the caller */
typedef struct {
    u8 ssid[0x20];
    s32 security; /* 0x20: 0 = none, 1, 2, 3 = WEP with 5, 13, 16 bytes, 4 and 5 = passphrase */
    s32 keyCount; /* 0x24 */
    u8 keys[4][0x20]; /* 0x28 */
    u8 passphrase[0x40]; /* 0xa8 */
} NetResult;

typedef struct {
    u8 b[4];
} Tag;

/* the key of the first messages: the two station addresses, the greater one first, and WARP */
typedef struct {
    Mac first;
    Mac second;
    Tag tag;
} FirstKey;

/* a scan */
typedef struct {
    s32 ssidLength;
    u8 ssid[0x24];
    Mac bssid; /* 0x28 */
    u16 privacy; /* 0x2e: 1 = the network has a key */
} ScanEntry;

typedef struct {
    s32 count;
    ScanEntry entries[1];
} ScanList;

typedef struct {
    u8 b[8];
} Block;

typedef struct {
    u32 state[4];
    u32 count[2]; /* bits, low word first */
    u8 buffer[64];
} Md5;

void SendNotify(void);
s32 ATERMi_ApConfigGetState(Status *status);
s32 PutMac(u8 *dst, const s8 *mac);
s32 PutHex(u8 *dst, s8 value);
void atermset_Free(void *p);
void *Calloc(u32 count, u32 size);
u32 atermset_GetTickCount(void);
void MD5Encode(u8 *digest, const void *data, u32 length);
void atermset_MD5_memset(s8 *dst, s32 value, u32 length);
void atermset_MD5_memcpy(u8 *dst, const u8 *src, u32 length);
void atermset_Decode(u32 *dst, const u8 *src, u32 length);
void atermset_Encode(u8 *dst, const u32 *src, u32 length);
void atermset_MD5Transform(u32 *state, const u8 *block);
void MY_MD5Final(u8 *digest, Md5 *md5);
void MY_MD5Update(Md5 *md5, const u8 *input, u32 length);
void MY_MD5Init(Md5 *md5);
void rijndaelDecrypt(const u32 *rk, s32 rounds, const u8 *ct, u8 *pt);
void rijndaelEncrypt(const u32 *rk, s32 rounds, const u8 *pt, u8 *ct);
s32 rijndaelKeySetupDec(u32 *rk, const u8 *key, s32 keyBits);
s32 rijndaelKeySetupEnc(u32 *rk, const u8 *key, s32 keyBits);
void aeskw_xor64(const u8 *a, const u8 *b, u8 *dst);
s32 keywrap_decrypt(Block *out, Block *in, u32 length, const u8 *key, u32 keyLength);
s32 keywrap_encrypt(u8 *out, const u8 *in, u32 length, const u8 *key, u32 keyLength);
void AutoConfigThread(void *arg);
s32 AutoConfigThreadEx(void);
s32 StoreNetParam(void);
s32 AsciiToHex(u8 *out, const s8 *text, s32 length);
s32 GetWLanSetElement(const u8 *message);
s32 GetMacEncKey(FirstKey *key, const Ov03SockAddr *from);
s32 GetAdapterMac(Mac *mac);
s32 SetSearchRes(u8 *out);
s32 GetCommandElement(const u8 *packet, s32 type, u8 *out, const u8 *key);
s32 IsSearchCommand(const u8 *packet, s32 *secure);
s32 SetSingleElement(u8 *out, s32 type, const void *data, s32 length);
u8 *SetElementData(u8 *out, s32 type, const void *data, s32 length);
s32 SetFrameData(u8 *out, s32 type, u8 *message, s32 length, const u8 *key);
const u8 *GetFirstElement(const u8 *message, u32 *type, u32 *length);
const u8 *GetElementData(const u8 **cursor, const u8 *end, u32 *type, u32 *length);
const u8 *GetFrameData(const u8 *packet, u32 *type, u32 *length);
s32 SendFrame(s32 sock, const Ov03SockAddr *from, const void *data, s32 length);
s32 SendBroadcast(s32 sock, const void *data, s32 length);
s32 SendFrameViaInterface(s32 sock, const Ov03SockAddr *to, const u8 *ownAddress, const void *data, s32 length);
s32 ScanAP(void);
s32 CheckAccessPoint(const ScanList *now, const ScanList *before, s32 *index);
void DisconnectAP(void);
s32 atermset_ConnectAP(void);
s32 FreeAtermApcNetwork(void);
s32 InitAtermApcNetwork(s32 apCount);
void atermset_alarmCallback(s32 event);
void AtermApc_callback(s32 event, s32 param);
s32 AtermApc_GetEvent(void);
void AtermApc_InitEventBuf(void);
void soFree(u32 name, void *p, s32 size);
void *soAlloc(u32 name, s32 size);
s32 APC_GetState(void);
s32 atermset_APC_Init(Ov03WcmCallback callback, void *work, u32 size);
s32 atermset_APC_Connect(const void *ap, const void *wep, u32 option);
s32 atermset_APC_End(void);
s32 atermset_APC_Disconnect(void);
s32 atermset_APC_SearchStart(const u8 *bssid, const u8 *essid, s32 length, u32 option);
s32 atermset_APC_GetAPList(void *dst, s32 max);
s32 atermset_APCi_MoveIdleState(void);

/* In the order of the public version, "= 0" as there: with it all variables stand as in the ROM (the compiler sorts by size and mixes
   equal sizes). The ten tables of 256 numbers are written out from the ROM */
/* 0x022531E4 */
u8 FrameData[PACKET_SIZE]; /* sAcPacket */
/* 0x022529E4 */
u8 ElementData[PACKET_SIZE]; /* sAcMessage */
/* 0x022525C4 */
u8 gAPSSID[0x22]; /* sAcApSsid */
/* 0x022525A4 */
u8 atermset_apci_essid_buf[0x20]; /* sAcEssid: the network to search for */
/* 0x02252584 */
u8 aKeySource[0x20]; /* sAcSessionKey: 8 bytes from the access point, 16 of ours */
/* 0x0225255C */
u8 aMacEncKey[0x10]; /* sAcKey: the key of the first messages */
/* 0x02252534 */
Mac btAdapterMAC; /* sAcOwnMac */
/* 0x02252544 */
u8 atermset_apci_bssid_buf[6]; /* sAcBssid: the access point to search for */
/* 0x0225253C */
Mac gAPMac; /* sAcApMac */
/* 0x02250350 */
BOOL bDebug = TRUE; /* sAcDebug */
/* 0x02250354 */
u32 gThreadStackSize = 0x800; /* sAcStackSize */
/* 0x02250358 */
u32 gAtermApTimeout = NO_DEADLINE; /* sAcDeadline, in milliseconds */
/* 0x0225034C */
u8 *lpElementData = ElementData + 8; /* sAcItems: the items of the message */
/* 0x0225035C */
s32 gMaxBssIdList = 0x40; /* sAcConfigApCount: written, never read */
/* 0x02250360 */
char gszStealth[] = "******"; /* sAcStealthSsid: the name of an access point that hides its own */
/* sAcSocConfig: 192.168.0.176, 255.255.255.0, 192.168.0.200, 192.168.0.32, big endian */
/* 0x022503BC */
Ov03SocConfig AtermSOConfig = {
    0,
    0x100,
    soAlloc,
    soFree,
    0,
    0xb000a8c0,
    0x00ffffff,
    0xc800a8c0,
    0x2000a8c0,
    0,
    0x1000,
    0x1000,
    0,
    0,
    { 0, 0 },
    NULL,
    NULL,
    NULL,
    "NINTENDO-DS",
    { 4, 0, 0 }
};
/* 0x02252790 */
NetSettings AutoProfile = { 0 }; /* sAcSettings */
/* 0x022526A8 */
NetResult gAtermApConfigParam = { 0 }; /* sAcResult */
/* 0x022525E8 */
Ov03Thread gAtermThread = { 0 }; /* sAcThread */
/* 0x0225256C */
Ov03Mutex AllocLock = { 0 }; /* sAcSocMutex */
/* 0x0225254C */
s32 event_buf[4] = { 0 }; /* sAcEvents */
/* 0x022524B0 */
u8 btAutoResult = 0; /* sAcHasSsid: the settings name the network */
/* 0x022524D0 */
BOOL bApConnect = FALSE; /* sAcConnected */
/* 0x022524EC */
void *apci_IWBuffer = NULL; /* sAcWcmWork */
/* 0x022524C4 */
s32 cbFrameData = 0; /* sAcPacketSize */
/* 0x022524D8 */
void *atermset_apci_Wep = NULL; /* sAcWepDesc */
/* 0x022524C8 */
s32 gAPId = 0; /* sAcApIndex: the access point that has opened its setup */
/* Td2 */
/* 0x0224CF8C */
const u32 atermset_Td2[256] = {
    0xa75051f4, 0x65537e41, 0xa4c31a17, 0x5e963a27, 0x6bcb3bab, 0x45f11f9d, 0x58abacfa, 0x03934be3,
    0xfa552030, 0x6df6ad76, 0x769188cc, 0x4c25f502, 0xd7fc4fe5, 0xcbd7c52a, 0x44802635, 0xa38fb562,
    0x5a49deb1, 0x1b6725ba, 0x0e9845ea, 0xc0e15dfe, 0x7502c32f, 0xf012814c, 0x97a38d46, 0xf9c66bd3,
    0x5fe7038f, 0x9c951592, 0x7aebbf6d, 0x59da9552, 0x832dd4be, 0x21d35874, 0x692949e0, 0xc8448ec9,
    0x896a75c2, 0x7978f48e, 0x3e6b9958, 0x71dd27b9, 0x4fb6bee1, 0xad17f088, 0xac66c920, 0x3ab47dce,
    0x4a1863df, 0x3182e51a, 0x33609751, 0x7f456253, 0x77e0b164, 0xae84bb6b, 0xa01cfe81, 0x2b94f908,
    0x68587048, 0xfd198f45, 0x6c8794de, 0xf8b7527b, 0xd323ab73, 0x02e2724b, 0x8f57e31f, 0xab2a6655,
    0x2807b2eb, 0xc2032fb5, 0x7b9a86c5, 0x08a5d337, 0x87f23028, 0xa5b223bf, 0x6aba0203, 0x825ced16,
    0x1c2b8acf, 0xb492a779, 0xf2f0f307, 0xe2a14e69, 0xf4cd65da, 0xbed50605, 0x621fd134, 0xfe8ac4a6,
    0x539d342e, 0x55a0a2f3, 0xe132058a, 0xeb75a4f6, 0xec390b83, 0xefaa4060, 0x9f065e71, 0x1051bd6e,
    0x8af93e21, 0x063d96dd, 0x05aedd3e, 0xbd464de6, 0x8db59154, 0x5d0571c4, 0xd46f0406, 0x15ff6050,
    0xfb241998, 0xe997d6bd, 0x43cc8940, 0x9e7767d9, 0x42bdb0e8, 0x8b880789, 0x5b38e719, 0xeedb79c8,
    0x0a47a17c, 0x0fe97c42, 0x1ec9f884, 0x00000000, 0x86830980, 0xed48322b, 0x70ac1e11, 0x724e6c5a,
    0xfffbfd0e, 0x38560f85, 0xd51e3dae, 0x3927362d, 0xd9640a0f, 0xa621685c, 0x54d19b5b, 0x2e3a2436,
    0x67b10c0a, 0xe70f9357, 0x96d2b4ee, 0x919e1b9b, 0xc54f80c0, 0x20a261dc, 0x4b695a77, 0x1a161c12,
    0xba0ae293, 0x2ae5c0a0, 0xe0433c22, 0x171d121b, 0x0d0b0e09, 0xc7adf28b, 0xa8b92db6, 0xa9c8141e,
    0x198557f1, 0x074caf75, 0xddbbee99, 0x60fda37f, 0x269ff701, 0xf5bc5c72, 0x3bc54466, 0x7e345bfb,
    0x29768b43, 0xc6dccb23, 0xfc68b6ed, 0xf163b8e4, 0xdccad731, 0x85104263, 0x22401397, 0x112084c6,
    0x247d854a, 0x3df8d2bb, 0x3211aef9, 0xa16dc729, 0x2f4b1d9e, 0x30f3dcb2, 0x52ec0d86, 0xe3d077c1,
    0x166c2bb3, 0xb999a970, 0x48fa1194, 0x642247e9, 0x8cc4a8fc, 0x3f1aa0f0, 0x2cd8567d, 0x90ef2233,
    0x4ec78749, 0xd1c1d938, 0xa2fe8cca, 0x0b3698d4, 0x81cfa6f5, 0xde28a57a, 0x8e26dab7, 0xbfa43fad,
    0x9de42c3a, 0x920d5078, 0xcc9b6a5f, 0x4662547e, 0x13c2f68d, 0xb8e890d8, 0xf75e2e39, 0xaff582c3,
    0x80be9f5d, 0x937c69d0, 0x2da96fd5, 0x12b3cf25, 0x993bc8ac, 0x7da71018, 0x636ee89c, 0xbb7bdb3b,
    0x7809cd26, 0x18f46e59, 0xb701ec9a, 0x9aa8834f, 0x6e65e695, 0xe67eaaff, 0xcf0821bc, 0xe8e6ef15,
    0x9bd9bae7, 0x36ce4a6f, 0x09d4ea9f, 0x7cd629b0, 0xb2af31a4, 0x23312a3f, 0x9430c6a5, 0x66c035a2,
    0xbc37744e, 0xcaa6fc82, 0xd0b0e090, 0xd81533a7, 0x984af104, 0xdaf741ec, 0x500e7fcd, 0xf62f1791,
    0xd68d764d, 0xb04d43ef, 0x4d54ccaa, 0x04dfe496, 0xb5e39ed1, 0x881b4c6a, 0x1fb8c12c, 0x517f4665,
    0xea049d5e, 0x355d018c, 0x7473fa87, 0x412efb0b, 0x1d5ab367, 0xd25292db, 0x5633e910, 0x47136dd6,
    0x618c9ad7, 0x0c7a37a1, 0x148e59f8, 0x3c89eb13, 0x27eecea9, 0xc935b761, 0xe5ede11c, 0xb13c7a47,
    0xdf599cd2, 0x733f55f2, 0xce791814, 0x37bf73c7, 0xcdea53f7, 0xaa5b5ffd, 0x6f14df3d, 0xdb867844,
    0xf381caaf, 0xc43eb968, 0x342c3824, 0x405fc2a3, 0xc372161d, 0x250cbce2, 0x498b283c, 0x9541ff0d,
    0x017139a8, 0xb3de080c, 0xe49cd8b4, 0xc1906456, 0x84617bcb, 0xb670d532, 0x5c74486c, 0x5742d0b8,
};
/* Td3 */
/* 0x0224D38C */
const u32 atermset_Td3[256] = {
    0xf4a75051, 0x4165537e, 0x17a4c31a, 0x275e963a, 0xab6bcb3b, 0x9d45f11f, 0xfa58abac, 0xe303934b,
    0x30fa5520, 0x766df6ad, 0xcc769188, 0x024c25f5, 0xe5d7fc4f, 0x2acbd7c5, 0x35448026, 0x62a38fb5,
    0xb15a49de, 0xba1b6725, 0xea0e9845, 0xfec0e15d, 0x2f7502c3, 0x4cf01281, 0x4697a38d, 0xd3f9c66b,
    0x8f5fe703, 0x929c9515, 0x6d7aebbf, 0x5259da95, 0xbe832dd4, 0x7421d358, 0xe0692949, 0xc9c8448e,
    0xc2896a75, 0x8e7978f4, 0x583e6b99, 0xb971dd27, 0xe14fb6be, 0x88ad17f0, 0x20ac66c9, 0xce3ab47d,
    0xdf4a1863, 0x1a3182e5, 0x51336097, 0x537f4562, 0x6477e0b1, 0x6bae84bb, 0x81a01cfe, 0x082b94f9,
    0x48685870, 0x45fd198f, 0xde6c8794, 0x7bf8b752, 0x73d323ab, 0x4b02e272, 0x1f8f57e3, 0x55ab2a66,
    0xeb2807b2, 0xb5c2032f, 0xc57b9a86, 0x3708a5d3, 0x2887f230, 0xbfa5b223, 0x036aba02, 0x16825ced,
    0xcf1c2b8a, 0x79b492a7, 0x07f2f0f3, 0x69e2a14e, 0xdaf4cd65, 0x05bed506, 0x34621fd1, 0xa6fe8ac4,
    0x2e539d34, 0xf355a0a2, 0x8ae13205, 0xf6eb75a4, 0x83ec390b, 0x60efaa40, 0x719f065e, 0x6e1051bd,
    0x218af93e, 0xdd063d96, 0x3e05aedd, 0xe6bd464d, 0x548db591, 0xc45d0571, 0x06d46f04, 0x5015ff60,
    0x98fb2419, 0xbde997d6, 0x4043cc89, 0xd99e7767, 0xe842bdb0, 0x898b8807, 0x195b38e7, 0xc8eedb79,
    0x7c0a47a1, 0x420fe97c, 0x841ec9f8, 0x00000000, 0x80868309, 0x2bed4832, 0x1170ac1e, 0x5a724e6c,
    0x0efffbfd, 0x8538560f, 0xaed51e3d, 0x2d392736, 0x0fd9640a, 0x5ca62168, 0x5b54d19b, 0x362e3a24,
    0x0a67b10c, 0x57e70f93, 0xee96d2b4, 0x9b919e1b, 0xc0c54f80, 0xdc20a261, 0x774b695a, 0x121a161c,
    0x93ba0ae2, 0xa02ae5c0, 0x22e0433c, 0x1b171d12, 0x090d0b0e, 0x8bc7adf2, 0xb6a8b92d, 0x1ea9c814,
    0xf1198557, 0x75074caf, 0x99ddbbee, 0x7f60fda3, 0x01269ff7, 0x72f5bc5c, 0x663bc544, 0xfb7e345b,
    0x4329768b, 0x23c6dccb, 0xedfc68b6, 0xe4f163b8, 0x31dccad7, 0x63851042, 0x97224013, 0xc6112084,
    0x4a247d85, 0xbb3df8d2, 0xf93211ae, 0x29a16dc7, 0x9e2f4b1d, 0xb230f3dc, 0x8652ec0d, 0xc1e3d077,
    0xb3166c2b, 0x70b999a9, 0x9448fa11, 0xe9642247, 0xfc8cc4a8, 0xf03f1aa0, 0x7d2cd856, 0x3390ef22,
    0x494ec787, 0x38d1c1d9, 0xcaa2fe8c, 0xd40b3698, 0xf581cfa6, 0x7ade28a5, 0xb78e26da, 0xadbfa43f,
    0x3a9de42c, 0x78920d50, 0x5fcc9b6a, 0x7e466254, 0x8d13c2f6, 0xd8b8e890, 0x39f75e2e, 0xc3aff582,
    0x5d80be9f, 0xd0937c69, 0xd52da96f, 0x2512b3cf, 0xac993bc8, 0x187da710, 0x9c636ee8, 0x3bbb7bdb,
    0x267809cd, 0x5918f46e, 0x9ab701ec, 0x4f9aa883, 0x956e65e6, 0xffe67eaa, 0xbccf0821, 0x15e8e6ef,
    0xe79bd9ba, 0x6f36ce4a, 0x9f09d4ea, 0xb07cd629, 0xa4b2af31, 0x3f23312a, 0xa59430c6, 0xa266c035,
    0x4ebc3774, 0x82caa6fc, 0x90d0b0e0, 0xa7d81533, 0x04984af1, 0xecdaf741, 0xcd500e7f, 0x91f62f17,
    0x4dd68d76, 0xefb04d43, 0xaa4d54cc, 0x9604dfe4, 0xd1b5e39e, 0x6a881b4c, 0x2c1fb8c1, 0x65517f46,
    0x5eea049d, 0x8c355d01, 0x877473fa, 0x0b412efb, 0x671d5ab3, 0xdbd25292, 0x105633e9, 0xd647136d,
    0xd7618c9a, 0xa10c7a37, 0xf8148e59, 0x133c89eb, 0xa927eece, 0x61c935b7, 0x1ce5ede1, 0x47b13c7a,
    0xd2df599c, 0xf2733f55, 0x14ce7918, 0xc737bf73, 0xf7cdea53, 0xfdaa5b5f, 0x3d6f14df, 0x44db8678,
    0xaff381ca, 0x68c43eb9, 0x24342c38, 0xa3405fc2, 0x1dc37216, 0xe2250cbc, 0x3c498b28, 0x0d9541ff,
    0xa8017139, 0x0cb3de08, 0xb4e49cd8, 0x56c19064, 0xcb84617b, 0x32b670d5, 0x6c5c7448, 0xb85742d0,
};
/* Td4 */
/* 0x0224D78C */
const u32 atermset_Td4[256] = {
    0x52525252, 0x09090909, 0x6a6a6a6a, 0xd5d5d5d5, 0x30303030, 0x36363636, 0xa5a5a5a5, 0x38383838,
    0xbfbfbfbf, 0x40404040, 0xa3a3a3a3, 0x9e9e9e9e, 0x81818181, 0xf3f3f3f3, 0xd7d7d7d7, 0xfbfbfbfb,
    0x7c7c7c7c, 0xe3e3e3e3, 0x39393939, 0x82828282, 0x9b9b9b9b, 0x2f2f2f2f, 0xffffffff, 0x87878787,
    0x34343434, 0x8e8e8e8e, 0x43434343, 0x44444444, 0xc4c4c4c4, 0xdededede, 0xe9e9e9e9, 0xcbcbcbcb,
    0x54545454, 0x7b7b7b7b, 0x94949494, 0x32323232, 0xa6a6a6a6, 0xc2c2c2c2, 0x23232323, 0x3d3d3d3d,
    0xeeeeeeee, 0x4c4c4c4c, 0x95959595, 0x0b0b0b0b, 0x42424242, 0xfafafafa, 0xc3c3c3c3, 0x4e4e4e4e,
    0x08080808, 0x2e2e2e2e, 0xa1a1a1a1, 0x66666666, 0x28282828, 0xd9d9d9d9, 0x24242424, 0xb2b2b2b2,
    0x76767676, 0x5b5b5b5b, 0xa2a2a2a2, 0x49494949, 0x6d6d6d6d, 0x8b8b8b8b, 0xd1d1d1d1, 0x25252525,
    0x72727272, 0xf8f8f8f8, 0xf6f6f6f6, 0x64646464, 0x86868686, 0x68686868, 0x98989898, 0x16161616,
    0xd4d4d4d4, 0xa4a4a4a4, 0x5c5c5c5c, 0xcccccccc, 0x5d5d5d5d, 0x65656565, 0xb6b6b6b6, 0x92929292,
    0x6c6c6c6c, 0x70707070, 0x48484848, 0x50505050, 0xfdfdfdfd, 0xedededed, 0xb9b9b9b9, 0xdadadada,
    0x5e5e5e5e, 0x15151515, 0x46464646, 0x57575757, 0xa7a7a7a7, 0x8d8d8d8d, 0x9d9d9d9d, 0x84848484,
    0x90909090, 0xd8d8d8d8, 0xabababab, 0x00000000, 0x8c8c8c8c, 0xbcbcbcbc, 0xd3d3d3d3, 0x0a0a0a0a,
    0xf7f7f7f7, 0xe4e4e4e4, 0x58585858, 0x05050505, 0xb8b8b8b8, 0xb3b3b3b3, 0x45454545, 0x06060606,
    0xd0d0d0d0, 0x2c2c2c2c, 0x1e1e1e1e, 0x8f8f8f8f, 0xcacacaca, 0x3f3f3f3f, 0x0f0f0f0f, 0x02020202,
    0xc1c1c1c1, 0xafafafaf, 0xbdbdbdbd, 0x03030303, 0x01010101, 0x13131313, 0x8a8a8a8a, 0x6b6b6b6b,
    0x3a3a3a3a, 0x91919191, 0x11111111, 0x41414141, 0x4f4f4f4f, 0x67676767, 0xdcdcdcdc, 0xeaeaeaea,
    0x97979797, 0xf2f2f2f2, 0xcfcfcfcf, 0xcececece, 0xf0f0f0f0, 0xb4b4b4b4, 0xe6e6e6e6, 0x73737373,
    0x96969696, 0xacacacac, 0x74747474, 0x22222222, 0xe7e7e7e7, 0xadadadad, 0x35353535, 0x85858585,
    0xe2e2e2e2, 0xf9f9f9f9, 0x37373737, 0xe8e8e8e8, 0x1c1c1c1c, 0x75757575, 0xdfdfdfdf, 0x6e6e6e6e,
    0x47474747, 0xf1f1f1f1, 0x1a1a1a1a, 0x71717171, 0x1d1d1d1d, 0x29292929, 0xc5c5c5c5, 0x89898989,
    0x6f6f6f6f, 0xb7b7b7b7, 0x62626262, 0x0e0e0e0e, 0xaaaaaaaa, 0x18181818, 0xbebebebe, 0x1b1b1b1b,
    0xfcfcfcfc, 0x56565656, 0x3e3e3e3e, 0x4b4b4b4b, 0xc6c6c6c6, 0xd2d2d2d2, 0x79797979, 0x20202020,
    0x9a9a9a9a, 0xdbdbdbdb, 0xc0c0c0c0, 0xfefefefe, 0x78787878, 0xcdcdcdcd, 0x5a5a5a5a, 0xf4f4f4f4,
    0x1f1f1f1f, 0xdddddddd, 0xa8a8a8a8, 0x33333333, 0x88888888, 0x07070707, 0xc7c7c7c7, 0x31313131,
    0xb1b1b1b1, 0x12121212, 0x10101010, 0x59595959, 0x27272727, 0x80808080, 0xecececec, 0x5f5f5f5f,
    0x60606060, 0x51515151, 0x7f7f7f7f, 0xa9a9a9a9, 0x19191919, 0xb5b5b5b5, 0x4a4a4a4a, 0x0d0d0d0d,
    0x2d2d2d2d, 0xe5e5e5e5, 0x7a7a7a7a, 0x9f9f9f9f, 0x93939393, 0xc9c9c9c9, 0x9c9c9c9c, 0xefefefef,
    0xa0a0a0a0, 0xe0e0e0e0, 0x3b3b3b3b, 0x4d4d4d4d, 0xaeaeaeae, 0x2a2a2a2a, 0xf5f5f5f5, 0xb0b0b0b0,
    0xc8c8c8c8, 0xebebebeb, 0xbbbbbbbb, 0x3c3c3c3c, 0x83838383, 0x53535353, 0x99999999, 0x61616161,
    0x17171717, 0x2b2b2b2b, 0x04040404, 0x7e7e7e7e, 0xbabababa, 0x77777777, 0xd6d6d6d6, 0x26262626,
    0xe1e1e1e1, 0x69696969, 0x14141414, 0x63636363, 0x55555555, 0x21212121, 0x0c0c0c0c, 0x7d7d7d7d,
};
/* Te0 */
/* 0x0224DB8C */
const u32 atermset_Te0[256] = {
    0xc66363a5, 0xf87c7c84, 0xee777799, 0xf67b7b8d, 0xfff2f20d, 0xd66b6bbd, 0xde6f6fb1, 0x91c5c554,
    0x60303050, 0x02010103, 0xce6767a9, 0x562b2b7d, 0xe7fefe19, 0xb5d7d762, 0x4dababe6, 0xec76769a,
    0x8fcaca45, 0x1f82829d, 0x89c9c940, 0xfa7d7d87, 0xeffafa15, 0xb25959eb, 0x8e4747c9, 0xfbf0f00b,
    0x41adadec, 0xb3d4d467, 0x5fa2a2fd, 0x45afafea, 0x239c9cbf, 0x53a4a4f7, 0xe4727296, 0x9bc0c05b,
    0x75b7b7c2, 0xe1fdfd1c, 0x3d9393ae, 0x4c26266a, 0x6c36365a, 0x7e3f3f41, 0xf5f7f702, 0x83cccc4f,
    0x6834345c, 0x51a5a5f4, 0xd1e5e534, 0xf9f1f108, 0xe2717193, 0xabd8d873, 0x62313153, 0x2a15153f,
    0x0804040c, 0x95c7c752, 0x46232365, 0x9dc3c35e, 0x30181828, 0x379696a1, 0x0a05050f, 0x2f9a9ab5,
    0x0e070709, 0x24121236, 0x1b80809b, 0xdfe2e23d, 0xcdebeb26, 0x4e272769, 0x7fb2b2cd, 0xea75759f,
    0x1209091b, 0x1d83839e, 0x582c2c74, 0x341a1a2e, 0x361b1b2d, 0xdc6e6eb2, 0xb45a5aee, 0x5ba0a0fb,
    0xa45252f6, 0x763b3b4d, 0xb7d6d661, 0x7db3b3ce, 0x5229297b, 0xdde3e33e, 0x5e2f2f71, 0x13848497,
    0xa65353f5, 0xb9d1d168, 0x00000000, 0xc1eded2c, 0x40202060, 0xe3fcfc1f, 0x79b1b1c8, 0xb65b5bed,
    0xd46a6abe, 0x8dcbcb46, 0x67bebed9, 0x7239394b, 0x944a4ade, 0x984c4cd4, 0xb05858e8, 0x85cfcf4a,
    0xbbd0d06b, 0xc5efef2a, 0x4faaaae5, 0xedfbfb16, 0x864343c5, 0x9a4d4dd7, 0x66333355, 0x11858594,
    0x8a4545cf, 0xe9f9f910, 0x04020206, 0xfe7f7f81, 0xa05050f0, 0x783c3c44, 0x259f9fba, 0x4ba8a8e3,
    0xa25151f3, 0x5da3a3fe, 0x804040c0, 0x058f8f8a, 0x3f9292ad, 0x219d9dbc, 0x70383848, 0xf1f5f504,
    0x63bcbcdf, 0x77b6b6c1, 0xafdada75, 0x42212163, 0x20101030, 0xe5ffff1a, 0xfdf3f30e, 0xbfd2d26d,
    0x81cdcd4c, 0x180c0c14, 0x26131335, 0xc3ecec2f, 0xbe5f5fe1, 0x359797a2, 0x884444cc, 0x2e171739,
    0x93c4c457, 0x55a7a7f2, 0xfc7e7e82, 0x7a3d3d47, 0xc86464ac, 0xba5d5de7, 0x3219192b, 0xe6737395,
    0xc06060a0, 0x19818198, 0x9e4f4fd1, 0xa3dcdc7f, 0x44222266, 0x542a2a7e, 0x3b9090ab, 0x0b888883,
    0x8c4646ca, 0xc7eeee29, 0x6bb8b8d3, 0x2814143c, 0xa7dede79, 0xbc5e5ee2, 0x160b0b1d, 0xaddbdb76,
    0xdbe0e03b, 0x64323256, 0x743a3a4e, 0x140a0a1e, 0x924949db, 0x0c06060a, 0x4824246c, 0xb85c5ce4,
    0x9fc2c25d, 0xbdd3d36e, 0x43acacef, 0xc46262a6, 0x399191a8, 0x319595a4, 0xd3e4e437, 0xf279798b,
    0xd5e7e732, 0x8bc8c843, 0x6e373759, 0xda6d6db7, 0x018d8d8c, 0xb1d5d564, 0x9c4e4ed2, 0x49a9a9e0,
    0xd86c6cb4, 0xac5656fa, 0xf3f4f407, 0xcfeaea25, 0xca6565af, 0xf47a7a8e, 0x47aeaee9, 0x10080818,
    0x6fbabad5, 0xf0787888, 0x4a25256f, 0x5c2e2e72, 0x381c1c24, 0x57a6a6f1, 0x73b4b4c7, 0x97c6c651,
    0xcbe8e823, 0xa1dddd7c, 0xe874749c, 0x3e1f1f21, 0x964b4bdd, 0x61bdbddc, 0x0d8b8b86, 0x0f8a8a85,
    0xe0707090, 0x7c3e3e42, 0x71b5b5c4, 0xcc6666aa, 0x904848d8, 0x06030305, 0xf7f6f601, 0x1c0e0e12,
    0xc26161a3, 0x6a35355f, 0xae5757f9, 0x69b9b9d0, 0x17868691, 0x99c1c158, 0x3a1d1d27, 0x279e9eb9,
    0xd9e1e138, 0xebf8f813, 0x2b9898b3, 0x22111133, 0xd26969bb, 0xa9d9d970, 0x078e8e89, 0x339494a7,
    0x2d9b9bb6, 0x3c1e1e22, 0x15878792, 0xc9e9e920, 0x87cece49, 0xaa5555ff, 0x50282878, 0xa5dfdf7a,
    0x038c8c8f, 0x59a1a1f8, 0x09898980, 0x1a0d0d17, 0x65bfbfda, 0xd7e6e631, 0x844242c6, 0xd06868b8,
    0x824141c3, 0x299999b0, 0x5a2d2d77, 0x1e0f0f11, 0x7bb0b0cb, 0xa85454fc, 0x6dbbbbd6, 0x2c16163a,
};
/* Te1 */
/* 0x0224DF8C */
const u32 atermset_Te1[256] = {
    0xa5c66363, 0x84f87c7c, 0x99ee7777, 0x8df67b7b, 0x0dfff2f2, 0xbdd66b6b, 0xb1de6f6f, 0x5491c5c5,
    0x50603030, 0x03020101, 0xa9ce6767, 0x7d562b2b, 0x19e7fefe, 0x62b5d7d7, 0xe64dabab, 0x9aec7676,
    0x458fcaca, 0x9d1f8282, 0x4089c9c9, 0x87fa7d7d, 0x15effafa, 0xebb25959, 0xc98e4747, 0x0bfbf0f0,
    0xec41adad, 0x67b3d4d4, 0xfd5fa2a2, 0xea45afaf, 0xbf239c9c, 0xf753a4a4, 0x96e47272, 0x5b9bc0c0,
    0xc275b7b7, 0x1ce1fdfd, 0xae3d9393, 0x6a4c2626, 0x5a6c3636, 0x417e3f3f, 0x02f5f7f7, 0x4f83cccc,
    0x5c683434, 0xf451a5a5, 0x34d1e5e5, 0x08f9f1f1, 0x93e27171, 0x73abd8d8, 0x53623131, 0x3f2a1515,
    0x0c080404, 0x5295c7c7, 0x65462323, 0x5e9dc3c3, 0x28301818, 0xa1379696, 0x0f0a0505, 0xb52f9a9a,
    0x090e0707, 0x36241212, 0x9b1b8080, 0x3ddfe2e2, 0x26cdebeb, 0x694e2727, 0xcd7fb2b2, 0x9fea7575,
    0x1b120909, 0x9e1d8383, 0x74582c2c, 0x2e341a1a, 0x2d361b1b, 0xb2dc6e6e, 0xeeb45a5a, 0xfb5ba0a0,
    0xf6a45252, 0x4d763b3b, 0x61b7d6d6, 0xce7db3b3, 0x7b522929, 0x3edde3e3, 0x715e2f2f, 0x97138484,
    0xf5a65353, 0x68b9d1d1, 0x00000000, 0x2cc1eded, 0x60402020, 0x1fe3fcfc, 0xc879b1b1, 0xedb65b5b,
    0xbed46a6a, 0x468dcbcb, 0xd967bebe, 0x4b723939, 0xde944a4a, 0xd4984c4c, 0xe8b05858, 0x4a85cfcf,
    0x6bbbd0d0, 0x2ac5efef, 0xe54faaaa, 0x16edfbfb, 0xc5864343, 0xd79a4d4d, 0x55663333, 0x94118585,
    0xcf8a4545, 0x10e9f9f9, 0x06040202, 0x81fe7f7f, 0xf0a05050, 0x44783c3c, 0xba259f9f, 0xe34ba8a8,
    0xf3a25151, 0xfe5da3a3, 0xc0804040, 0x8a058f8f, 0xad3f9292, 0xbc219d9d, 0x48703838, 0x04f1f5f5,
    0xdf63bcbc, 0xc177b6b6, 0x75afdada, 0x63422121, 0x30201010, 0x1ae5ffff, 0x0efdf3f3, 0x6dbfd2d2,
    0x4c81cdcd, 0x14180c0c, 0x35261313, 0x2fc3ecec, 0xe1be5f5f, 0xa2359797, 0xcc884444, 0x392e1717,
    0x5793c4c4, 0xf255a7a7, 0x82fc7e7e, 0x477a3d3d, 0xacc86464, 0xe7ba5d5d, 0x2b321919, 0x95e67373,
    0xa0c06060, 0x98198181, 0xd19e4f4f, 0x7fa3dcdc, 0x66442222, 0x7e542a2a, 0xab3b9090, 0x830b8888,
    0xca8c4646, 0x29c7eeee, 0xd36bb8b8, 0x3c281414, 0x79a7dede, 0xe2bc5e5e, 0x1d160b0b, 0x76addbdb,
    0x3bdbe0e0, 0x56643232, 0x4e743a3a, 0x1e140a0a, 0xdb924949, 0x0a0c0606, 0x6c482424, 0xe4b85c5c,
    0x5d9fc2c2, 0x6ebdd3d3, 0xef43acac, 0xa6c46262, 0xa8399191, 0xa4319595, 0x37d3e4e4, 0x8bf27979,
    0x32d5e7e7, 0x438bc8c8, 0x596e3737, 0xb7da6d6d, 0x8c018d8d, 0x64b1d5d5, 0xd29c4e4e, 0xe049a9a9,
    0xb4d86c6c, 0xfaac5656, 0x07f3f4f4, 0x25cfeaea, 0xafca6565, 0x8ef47a7a, 0xe947aeae, 0x18100808,
    0xd56fbaba, 0x88f07878, 0x6f4a2525, 0x725c2e2e, 0x24381c1c, 0xf157a6a6, 0xc773b4b4, 0x5197c6c6,
    0x23cbe8e8, 0x7ca1dddd, 0x9ce87474, 0x213e1f1f, 0xdd964b4b, 0xdc61bdbd, 0x860d8b8b, 0x850f8a8a,
    0x90e07070, 0x427c3e3e, 0xc471b5b5, 0xaacc6666, 0xd8904848, 0x05060303, 0x01f7f6f6, 0x121c0e0e,
    0xa3c26161, 0x5f6a3535, 0xf9ae5757, 0xd069b9b9, 0x91178686, 0x5899c1c1, 0x273a1d1d, 0xb9279e9e,
    0x38d9e1e1, 0x13ebf8f8, 0xb32b9898, 0x33221111, 0xbbd26969, 0x70a9d9d9, 0x89078e8e, 0xa7339494,
    0xb62d9b9b, 0x223c1e1e, 0x92158787, 0x20c9e9e9, 0x4987cece, 0xffaa5555, 0x78502828, 0x7aa5dfdf,
    0x8f038c8c, 0xf859a1a1, 0x80098989, 0x171a0d0d, 0xda65bfbf, 0x31d7e6e6, 0xc6844242, 0xb8d06868,
    0xc3824141, 0xb0299999, 0x775a2d2d, 0x111e0f0f, 0xcb7bb0b0, 0xfca85454, 0xd66dbbbb, 0x3a2c1616,
};
/* Te2 */
/* 0x0224E38C */
const u32 atermset_Te2[256] = {
    0x63a5c663, 0x7c84f87c, 0x7799ee77, 0x7b8df67b, 0xf20dfff2, 0x6bbdd66b, 0x6fb1de6f, 0xc55491c5,
    0x30506030, 0x01030201, 0x67a9ce67, 0x2b7d562b, 0xfe19e7fe, 0xd762b5d7, 0xabe64dab, 0x769aec76,
    0xca458fca, 0x829d1f82, 0xc94089c9, 0x7d87fa7d, 0xfa15effa, 0x59ebb259, 0x47c98e47, 0xf00bfbf0,
    0xadec41ad, 0xd467b3d4, 0xa2fd5fa2, 0xafea45af, 0x9cbf239c, 0xa4f753a4, 0x7296e472, 0xc05b9bc0,
    0xb7c275b7, 0xfd1ce1fd, 0x93ae3d93, 0x266a4c26, 0x365a6c36, 0x3f417e3f, 0xf702f5f7, 0xcc4f83cc,
    0x345c6834, 0xa5f451a5, 0xe534d1e5, 0xf108f9f1, 0x7193e271, 0xd873abd8, 0x31536231, 0x153f2a15,
    0x040c0804, 0xc75295c7, 0x23654623, 0xc35e9dc3, 0x18283018, 0x96a13796, 0x050f0a05, 0x9ab52f9a,
    0x07090e07, 0x12362412, 0x809b1b80, 0xe23ddfe2, 0xeb26cdeb, 0x27694e27, 0xb2cd7fb2, 0x759fea75,
    0x091b1209, 0x839e1d83, 0x2c74582c, 0x1a2e341a, 0x1b2d361b, 0x6eb2dc6e, 0x5aeeb45a, 0xa0fb5ba0,
    0x52f6a452, 0x3b4d763b, 0xd661b7d6, 0xb3ce7db3, 0x297b5229, 0xe33edde3, 0x2f715e2f, 0x84971384,
    0x53f5a653, 0xd168b9d1, 0x00000000, 0xed2cc1ed, 0x20604020, 0xfc1fe3fc, 0xb1c879b1, 0x5bedb65b,
    0x6abed46a, 0xcb468dcb, 0xbed967be, 0x394b7239, 0x4ade944a, 0x4cd4984c, 0x58e8b058, 0xcf4a85cf,
    0xd06bbbd0, 0xef2ac5ef, 0xaae54faa, 0xfb16edfb, 0x43c58643, 0x4dd79a4d, 0x33556633, 0x85941185,
    0x45cf8a45, 0xf910e9f9, 0x02060402, 0x7f81fe7f, 0x50f0a050, 0x3c44783c, 0x9fba259f, 0xa8e34ba8,
    0x51f3a251, 0xa3fe5da3, 0x40c08040, 0x8f8a058f, 0x92ad3f92, 0x9dbc219d, 0x38487038, 0xf504f1f5,
    0xbcdf63bc, 0xb6c177b6, 0xda75afda, 0x21634221, 0x10302010, 0xff1ae5ff, 0xf30efdf3, 0xd26dbfd2,
    0xcd4c81cd, 0x0c14180c, 0x13352613, 0xec2fc3ec, 0x5fe1be5f, 0x97a23597, 0x44cc8844, 0x17392e17,
    0xc45793c4, 0xa7f255a7, 0x7e82fc7e, 0x3d477a3d, 0x64acc864, 0x5de7ba5d, 0x192b3219, 0x7395e673,
    0x60a0c060, 0x81981981, 0x4fd19e4f, 0xdc7fa3dc, 0x22664422, 0x2a7e542a, 0x90ab3b90, 0x88830b88,
    0x46ca8c46, 0xee29c7ee, 0xb8d36bb8, 0x143c2814, 0xde79a7de, 0x5ee2bc5e, 0x0b1d160b, 0xdb76addb,
    0xe03bdbe0, 0x32566432, 0x3a4e743a, 0x0a1e140a, 0x49db9249, 0x060a0c06, 0x246c4824, 0x5ce4b85c,
    0xc25d9fc2, 0xd36ebdd3, 0xacef43ac, 0x62a6c462, 0x91a83991, 0x95a43195, 0xe437d3e4, 0x798bf279,
    0xe732d5e7, 0xc8438bc8, 0x37596e37, 0x6db7da6d, 0x8d8c018d, 0xd564b1d5, 0x4ed29c4e, 0xa9e049a9,
    0x6cb4d86c, 0x56faac56, 0xf407f3f4, 0xea25cfea, 0x65afca65, 0x7a8ef47a, 0xaee947ae, 0x08181008,
    0xbad56fba, 0x7888f078, 0x256f4a25, 0x2e725c2e, 0x1c24381c, 0xa6f157a6, 0xb4c773b4, 0xc65197c6,
    0xe823cbe8, 0xdd7ca1dd, 0x749ce874, 0x1f213e1f, 0x4bdd964b, 0xbddc61bd, 0x8b860d8b, 0x8a850f8a,
    0x7090e070, 0x3e427c3e, 0xb5c471b5, 0x66aacc66, 0x48d89048, 0x03050603, 0xf601f7f6, 0x0e121c0e,
    0x61a3c261, 0x355f6a35, 0x57f9ae57, 0xb9d069b9, 0x86911786, 0xc15899c1, 0x1d273a1d, 0x9eb9279e,
    0xe138d9e1, 0xf813ebf8, 0x98b32b98, 0x11332211, 0x69bbd269, 0xd970a9d9, 0x8e89078e, 0x94a73394,
    0x9bb62d9b, 0x1e223c1e, 0x87921587, 0xe920c9e9, 0xce4987ce, 0x55ffaa55, 0x28785028, 0xdf7aa5df,
    0x8c8f038c, 0xa1f859a1, 0x89800989, 0x0d171a0d, 0xbfda65bf, 0xe631d7e6, 0x42c68442, 0x68b8d068,
    0x41c38241, 0x99b02999, 0x2d775a2d, 0x0f111e0f, 0xb0cb7bb0, 0x54fca854, 0xbbd66dbb, 0x163a2c16,
};
/* Te3 */
/* 0x0224E78C */
const u32 atermset_Te3[256] = {
    0x6363a5c6, 0x7c7c84f8, 0x777799ee, 0x7b7b8df6, 0xf2f20dff, 0x6b6bbdd6, 0x6f6fb1de, 0xc5c55491,
    0x30305060, 0x01010302, 0x6767a9ce, 0x2b2b7d56, 0xfefe19e7, 0xd7d762b5, 0xababe64d, 0x76769aec,
    0xcaca458f, 0x82829d1f, 0xc9c94089, 0x7d7d87fa, 0xfafa15ef, 0x5959ebb2, 0x4747c98e, 0xf0f00bfb,
    0xadadec41, 0xd4d467b3, 0xa2a2fd5f, 0xafafea45, 0x9c9cbf23, 0xa4a4f753, 0x727296e4, 0xc0c05b9b,
    0xb7b7c275, 0xfdfd1ce1, 0x9393ae3d, 0x26266a4c, 0x36365a6c, 0x3f3f417e, 0xf7f702f5, 0xcccc4f83,
    0x34345c68, 0xa5a5f451, 0xe5e534d1, 0xf1f108f9, 0x717193e2, 0xd8d873ab, 0x31315362, 0x15153f2a,
    0x04040c08, 0xc7c75295, 0x23236546, 0xc3c35e9d, 0x18182830, 0x9696a137, 0x05050f0a, 0x9a9ab52f,
    0x0707090e, 0x12123624, 0x80809b1b, 0xe2e23ddf, 0xebeb26cd, 0x2727694e, 0xb2b2cd7f, 0x75759fea,
    0x09091b12, 0x83839e1d, 0x2c2c7458, 0x1a1a2e34, 0x1b1b2d36, 0x6e6eb2dc, 0x5a5aeeb4, 0xa0a0fb5b,
    0x5252f6a4, 0x3b3b4d76, 0xd6d661b7, 0xb3b3ce7d, 0x29297b52, 0xe3e33edd, 0x2f2f715e, 0x84849713,
    0x5353f5a6, 0xd1d168b9, 0x00000000, 0xeded2cc1, 0x20206040, 0xfcfc1fe3, 0xb1b1c879, 0x5b5bedb6,
    0x6a6abed4, 0xcbcb468d, 0xbebed967, 0x39394b72, 0x4a4ade94, 0x4c4cd498, 0x5858e8b0, 0xcfcf4a85,
    0xd0d06bbb, 0xefef2ac5, 0xaaaae54f, 0xfbfb16ed, 0x4343c586, 0x4d4dd79a, 0x33335566, 0x85859411,
    0x4545cf8a, 0xf9f910e9, 0x02020604, 0x7f7f81fe, 0x5050f0a0, 0x3c3c4478, 0x9f9fba25, 0xa8a8e34b,
    0x5151f3a2, 0xa3a3fe5d, 0x4040c080, 0x8f8f8a05, 0x9292ad3f, 0x9d9dbc21, 0x38384870, 0xf5f504f1,
    0xbcbcdf63, 0xb6b6c177, 0xdada75af, 0x21216342, 0x10103020, 0xffff1ae5, 0xf3f30efd, 0xd2d26dbf,
    0xcdcd4c81, 0x0c0c1418, 0x13133526, 0xecec2fc3, 0x5f5fe1be, 0x9797a235, 0x4444cc88, 0x1717392e,
    0xc4c45793, 0xa7a7f255, 0x7e7e82fc, 0x3d3d477a, 0x6464acc8, 0x5d5de7ba, 0x19192b32, 0x737395e6,
    0x6060a0c0, 0x81819819, 0x4f4fd19e, 0xdcdc7fa3, 0x22226644, 0x2a2a7e54, 0x9090ab3b, 0x8888830b,
    0x4646ca8c, 0xeeee29c7, 0xb8b8d36b, 0x14143c28, 0xdede79a7, 0x5e5ee2bc, 0x0b0b1d16, 0xdbdb76ad,
    0xe0e03bdb, 0x32325664, 0x3a3a4e74, 0x0a0a1e14, 0x4949db92, 0x06060a0c, 0x24246c48, 0x5c5ce4b8,
    0xc2c25d9f, 0xd3d36ebd, 0xacacef43, 0x6262a6c4, 0x9191a839, 0x9595a431, 0xe4e437d3, 0x79798bf2,
    0xe7e732d5, 0xc8c8438b, 0x3737596e, 0x6d6db7da, 0x8d8d8c01, 0xd5d564b1, 0x4e4ed29c, 0xa9a9e049,
    0x6c6cb4d8, 0x5656faac, 0xf4f407f3, 0xeaea25cf, 0x6565afca, 0x7a7a8ef4, 0xaeaee947, 0x08081810,
    0xbabad56f, 0x787888f0, 0x25256f4a, 0x2e2e725c, 0x1c1c2438, 0xa6a6f157, 0xb4b4c773, 0xc6c65197,
    0xe8e823cb, 0xdddd7ca1, 0x74749ce8, 0x1f1f213e, 0x4b4bdd96, 0xbdbddc61, 0x8b8b860d, 0x8a8a850f,
    0x707090e0, 0x3e3e427c, 0xb5b5c471, 0x6666aacc, 0x4848d890, 0x03030506, 0xf6f601f7, 0x0e0e121c,
    0x6161a3c2, 0x35355f6a, 0x5757f9ae, 0xb9b9d069, 0x86869117, 0xc1c15899, 0x1d1d273a, 0x9e9eb927,
    0xe1e138d9, 0xf8f813eb, 0x9898b32b, 0x11113322, 0x6969bbd2, 0xd9d970a9, 0x8e8e8907, 0x9494a733,
    0x9b9bb62d, 0x1e1e223c, 0x87879215, 0xe9e920c9, 0xcece4987, 0x5555ffaa, 0x28287850, 0xdfdf7aa5,
    0x8c8c8f03, 0xa1a1f859, 0x89898009, 0x0d0d171a, 0xbfbfda65, 0xe6e631d7, 0x4242c684, 0x6868b8d0,
    0x4141c382, 0x9999b029, 0x2d2d775a, 0x0f0f111e, 0xb0b0cb7b, 0x5454fca8, 0xbbbbd66d, 0x16163a2c,
};
/* Te4 */
/* 0x0224EB8C */
const u32 atermset_Te4[256] = {
    0x63636363, 0x7c7c7c7c, 0x77777777, 0x7b7b7b7b, 0xf2f2f2f2, 0x6b6b6b6b, 0x6f6f6f6f, 0xc5c5c5c5,
    0x30303030, 0x01010101, 0x67676767, 0x2b2b2b2b, 0xfefefefe, 0xd7d7d7d7, 0xabababab, 0x76767676,
    0xcacacaca, 0x82828282, 0xc9c9c9c9, 0x7d7d7d7d, 0xfafafafa, 0x59595959, 0x47474747, 0xf0f0f0f0,
    0xadadadad, 0xd4d4d4d4, 0xa2a2a2a2, 0xafafafaf, 0x9c9c9c9c, 0xa4a4a4a4, 0x72727272, 0xc0c0c0c0,
    0xb7b7b7b7, 0xfdfdfdfd, 0x93939393, 0x26262626, 0x36363636, 0x3f3f3f3f, 0xf7f7f7f7, 0xcccccccc,
    0x34343434, 0xa5a5a5a5, 0xe5e5e5e5, 0xf1f1f1f1, 0x71717171, 0xd8d8d8d8, 0x31313131, 0x15151515,
    0x04040404, 0xc7c7c7c7, 0x23232323, 0xc3c3c3c3, 0x18181818, 0x96969696, 0x05050505, 0x9a9a9a9a,
    0x07070707, 0x12121212, 0x80808080, 0xe2e2e2e2, 0xebebebeb, 0x27272727, 0xb2b2b2b2, 0x75757575,
    0x09090909, 0x83838383, 0x2c2c2c2c, 0x1a1a1a1a, 0x1b1b1b1b, 0x6e6e6e6e, 0x5a5a5a5a, 0xa0a0a0a0,
    0x52525252, 0x3b3b3b3b, 0xd6d6d6d6, 0xb3b3b3b3, 0x29292929, 0xe3e3e3e3, 0x2f2f2f2f, 0x84848484,
    0x53535353, 0xd1d1d1d1, 0x00000000, 0xedededed, 0x20202020, 0xfcfcfcfc, 0xb1b1b1b1, 0x5b5b5b5b,
    0x6a6a6a6a, 0xcbcbcbcb, 0xbebebebe, 0x39393939, 0x4a4a4a4a, 0x4c4c4c4c, 0x58585858, 0xcfcfcfcf,
    0xd0d0d0d0, 0xefefefef, 0xaaaaaaaa, 0xfbfbfbfb, 0x43434343, 0x4d4d4d4d, 0x33333333, 0x85858585,
    0x45454545, 0xf9f9f9f9, 0x02020202, 0x7f7f7f7f, 0x50505050, 0x3c3c3c3c, 0x9f9f9f9f, 0xa8a8a8a8,
    0x51515151, 0xa3a3a3a3, 0x40404040, 0x8f8f8f8f, 0x92929292, 0x9d9d9d9d, 0x38383838, 0xf5f5f5f5,
    0xbcbcbcbc, 0xb6b6b6b6, 0xdadadada, 0x21212121, 0x10101010, 0xffffffff, 0xf3f3f3f3, 0xd2d2d2d2,
    0xcdcdcdcd, 0x0c0c0c0c, 0x13131313, 0xecececec, 0x5f5f5f5f, 0x97979797, 0x44444444, 0x17171717,
    0xc4c4c4c4, 0xa7a7a7a7, 0x7e7e7e7e, 0x3d3d3d3d, 0x64646464, 0x5d5d5d5d, 0x19191919, 0x73737373,
    0x60606060, 0x81818181, 0x4f4f4f4f, 0xdcdcdcdc, 0x22222222, 0x2a2a2a2a, 0x90909090, 0x88888888,
    0x46464646, 0xeeeeeeee, 0xb8b8b8b8, 0x14141414, 0xdededede, 0x5e5e5e5e, 0x0b0b0b0b, 0xdbdbdbdb,
    0xe0e0e0e0, 0x32323232, 0x3a3a3a3a, 0x0a0a0a0a, 0x49494949, 0x06060606, 0x24242424, 0x5c5c5c5c,
    0xc2c2c2c2, 0xd3d3d3d3, 0xacacacac, 0x62626262, 0x91919191, 0x95959595, 0xe4e4e4e4, 0x79797979,
    0xe7e7e7e7, 0xc8c8c8c8, 0x37373737, 0x6d6d6d6d, 0x8d8d8d8d, 0xd5d5d5d5, 0x4e4e4e4e, 0xa9a9a9a9,
    0x6c6c6c6c, 0x56565656, 0xf4f4f4f4, 0xeaeaeaea, 0x65656565, 0x7a7a7a7a, 0xaeaeaeae, 0x08080808,
    0xbabababa, 0x78787878, 0x25252525, 0x2e2e2e2e, 0x1c1c1c1c, 0xa6a6a6a6, 0xb4b4b4b4, 0xc6c6c6c6,
    0xe8e8e8e8, 0xdddddddd, 0x74747474, 0x1f1f1f1f, 0x4b4b4b4b, 0xbdbdbdbd, 0x8b8b8b8b, 0x8a8a8a8a,
    0x70707070, 0x3e3e3e3e, 0xb5b5b5b5, 0x66666666, 0x48484848, 0x03030303, 0xf6f6f6f6, 0x0e0e0e0e,
    0x61616161, 0x35353535, 0x57575757, 0xb9b9b9b9, 0x86868686, 0xc1c1c1c1, 0x1d1d1d1d, 0x9e9e9e9e,
    0xe1e1e1e1, 0xf8f8f8f8, 0x98989898, 0x11111111, 0x69696969, 0xd9d9d9d9, 0x8e8e8e8e, 0x94949494,
    0x9b9b9b9b, 0x1e1e1e1e, 0x87878787, 0xe9e9e9e9, 0xcececece, 0x55555555, 0x28282828, 0xdfdfdfdf,
    0x8c8c8c8c, 0xa1a1a1a1, 0x89898989, 0x0d0d0d0d, 0xbfbfbfbf, 0xe6e6e6e6, 0x42424242, 0x68686868,
    0x41414141, 0x99999999, 0x2d2d2d2d, 0x0f0f0f0f, 0xb0b0b0b0, 0x54545454, 0xbbbbbbbb, 0x16161616,
};
/* Td0 */
/* 0x0224EF8C */
const u32 atermset_Td0[256] = {
    0x51f4a750, 0x7e416553, 0x1a17a4c3, 0x3a275e96, 0x3bab6bcb, 0x1f9d45f1, 0xacfa58ab, 0x4be30393,
    0x2030fa55, 0xad766df6, 0x88cc7691, 0xf5024c25, 0x4fe5d7fc, 0xc52acbd7, 0x26354480, 0xb562a38f,
    0xdeb15a49, 0x25ba1b67, 0x45ea0e98, 0x5dfec0e1, 0xc32f7502, 0x814cf012, 0x8d4697a3, 0x6bd3f9c6,
    0x038f5fe7, 0x15929c95, 0xbf6d7aeb, 0x955259da, 0xd4be832d, 0x587421d3, 0x49e06929, 0x8ec9c844,
    0x75c2896a, 0xf48e7978, 0x99583e6b, 0x27b971dd, 0xbee14fb6, 0xf088ad17, 0xc920ac66, 0x7dce3ab4,
    0x63df4a18, 0xe51a3182, 0x97513360, 0x62537f45, 0xb16477e0, 0xbb6bae84, 0xfe81a01c, 0xf9082b94,
    0x70486858, 0x8f45fd19, 0x94de6c87, 0x527bf8b7, 0xab73d323, 0x724b02e2, 0xe31f8f57, 0x6655ab2a,
    0xb2eb2807, 0x2fb5c203, 0x86c57b9a, 0xd33708a5, 0x302887f2, 0x23bfa5b2, 0x02036aba, 0xed16825c,
    0x8acf1c2b, 0xa779b492, 0xf307f2f0, 0x4e69e2a1, 0x65daf4cd, 0x0605bed5, 0xd134621f, 0xc4a6fe8a,
    0x342e539d, 0xa2f355a0, 0x058ae132, 0xa4f6eb75, 0x0b83ec39, 0x4060efaa, 0x5e719f06, 0xbd6e1051,
    0x3e218af9, 0x96dd063d, 0xdd3e05ae, 0x4de6bd46, 0x91548db5, 0x71c45d05, 0x0406d46f, 0x605015ff,
    0x1998fb24, 0xd6bde997, 0x894043cc, 0x67d99e77, 0xb0e842bd, 0x07898b88, 0xe7195b38, 0x79c8eedb,
    0xa17c0a47, 0x7c420fe9, 0xf8841ec9, 0x00000000, 0x09808683, 0x322bed48, 0x1e1170ac, 0x6c5a724e,
    0xfd0efffb, 0x0f853856, 0x3daed51e, 0x362d3927, 0x0a0fd964, 0x685ca621, 0x9b5b54d1, 0x24362e3a,
    0x0c0a67b1, 0x9357e70f, 0xb4ee96d2, 0x1b9b919e, 0x80c0c54f, 0x61dc20a2, 0x5a774b69, 0x1c121a16,
    0xe293ba0a, 0xc0a02ae5, 0x3c22e043, 0x121b171d, 0x0e090d0b, 0xf28bc7ad, 0x2db6a8b9, 0x141ea9c8,
    0x57f11985, 0xaf75074c, 0xee99ddbb, 0xa37f60fd, 0xf701269f, 0x5c72f5bc, 0x44663bc5, 0x5bfb7e34,
    0x8b432976, 0xcb23c6dc, 0xb6edfc68, 0xb8e4f163, 0xd731dcca, 0x42638510, 0x13972240, 0x84c61120,
    0x854a247d, 0xd2bb3df8, 0xaef93211, 0xc729a16d, 0x1d9e2f4b, 0xdcb230f3, 0x0d8652ec, 0x77c1e3d0,
    0x2bb3166c, 0xa970b999, 0x119448fa, 0x47e96422, 0xa8fc8cc4, 0xa0f03f1a, 0x567d2cd8, 0x223390ef,
    0x87494ec7, 0xd938d1c1, 0x8ccaa2fe, 0x98d40b36, 0xa6f581cf, 0xa57ade28, 0xdab78e26, 0x3fadbfa4,
    0x2c3a9de4, 0x5078920d, 0x6a5fcc9b, 0x547e4662, 0xf68d13c2, 0x90d8b8e8, 0x2e39f75e, 0x82c3aff5,
    0x9f5d80be, 0x69d0937c, 0x6fd52da9, 0xcf2512b3, 0xc8ac993b, 0x10187da7, 0xe89c636e, 0xdb3bbb7b,
    0xcd267809, 0x6e5918f4, 0xec9ab701, 0x834f9aa8, 0xe6956e65, 0xaaffe67e, 0x21bccf08, 0xef15e8e6,
    0xbae79bd9, 0x4a6f36ce, 0xea9f09d4, 0x29b07cd6, 0x31a4b2af, 0x2a3f2331, 0xc6a59430, 0x35a266c0,
    0x744ebc37, 0xfc82caa6, 0xe090d0b0, 0x33a7d815, 0xf104984a, 0x41ecdaf7, 0x7fcd500e, 0x1791f62f,
    0x764dd68d, 0x43efb04d, 0xccaa4d54, 0xe49604df, 0x9ed1b5e3, 0x4c6a881b, 0xc12c1fb8, 0x4665517f,
    0x9d5eea04, 0x018c355d, 0xfa877473, 0xfb0b412e, 0xb3671d5a, 0x92dbd252, 0xe9105633, 0x6dd64713,
    0x9ad7618c, 0x37a10c7a, 0x59f8148e, 0xeb133c89, 0xcea927ee, 0xb761c935, 0xe11ce5ed, 0x7a47b13c,
    0x9cd2df59, 0x55f2733f, 0x1814ce79, 0x73c737bf, 0x53f7cdea, 0x5ffdaa5b, 0xdf3d6f14, 0x7844db86,
    0xcaaff381, 0xb968c43e, 0x3824342c, 0xc2a3405f, 0x161dc372, 0xbce2250c, 0x283c498b, 0xff0d9541,
    0x39a80171, 0x080cb3de, 0xd8b4e49c, 0x6456c190, 0x7bcb8461, 0xd532b670, 0x486c5c74, 0xd0b85742,
};
/* Td1 */
/* 0x0224F38C */
const u32 atermset_Td1[256] = {
    0x5051f4a7, 0x537e4165, 0xc31a17a4, 0x963a275e, 0xcb3bab6b, 0xf11f9d45, 0xabacfa58, 0x934be303,
    0x552030fa, 0xf6ad766d, 0x9188cc76, 0x25f5024c, 0xfc4fe5d7, 0xd7c52acb, 0x80263544, 0x8fb562a3,
    0x49deb15a, 0x6725ba1b, 0x9845ea0e, 0xe15dfec0, 0x02c32f75, 0x12814cf0, 0xa38d4697, 0xc66bd3f9,
    0xe7038f5f, 0x9515929c, 0xebbf6d7a, 0xda955259, 0x2dd4be83, 0xd3587421, 0x2949e069, 0x448ec9c8,
    0x6a75c289, 0x78f48e79, 0x6b99583e, 0xdd27b971, 0xb6bee14f, 0x17f088ad, 0x66c920ac, 0xb47dce3a,
    0x1863df4a, 0x82e51a31, 0x60975133, 0x4562537f, 0xe0b16477, 0x84bb6bae, 0x1cfe81a0, 0x94f9082b,
    0x58704868, 0x198f45fd, 0x8794de6c, 0xb7527bf8, 0x23ab73d3, 0xe2724b02, 0x57e31f8f, 0x2a6655ab,
    0x07b2eb28, 0x032fb5c2, 0x9a86c57b, 0xa5d33708, 0xf2302887, 0xb223bfa5, 0xba02036a, 0x5ced1682,
    0x2b8acf1c, 0x92a779b4, 0xf0f307f2, 0xa14e69e2, 0xcd65daf4, 0xd50605be, 0x1fd13462, 0x8ac4a6fe,
    0x9d342e53, 0xa0a2f355, 0x32058ae1, 0x75a4f6eb, 0x390b83ec, 0xaa4060ef, 0x065e719f, 0x51bd6e10,
    0xf93e218a, 0x3d96dd06, 0xaedd3e05, 0x464de6bd, 0xb591548d, 0x0571c45d, 0x6f0406d4, 0xff605015,
    0x241998fb, 0x97d6bde9, 0xcc894043, 0x7767d99e, 0xbdb0e842, 0x8807898b, 0x38e7195b, 0xdb79c8ee,
    0x47a17c0a, 0xe97c420f, 0xc9f8841e, 0x00000000, 0x83098086, 0x48322bed, 0xac1e1170, 0x4e6c5a72,
    0xfbfd0eff, 0x560f8538, 0x1e3daed5, 0x27362d39, 0x640a0fd9, 0x21685ca6, 0xd19b5b54, 0x3a24362e,
    0xb10c0a67, 0x0f9357e7, 0xd2b4ee96, 0x9e1b9b91, 0x4f80c0c5, 0xa261dc20, 0x695a774b, 0x161c121a,
    0x0ae293ba, 0xe5c0a02a, 0x433c22e0, 0x1d121b17, 0x0b0e090d, 0xadf28bc7, 0xb92db6a8, 0xc8141ea9,
    0x8557f119, 0x4caf7507, 0xbbee99dd, 0xfda37f60, 0x9ff70126, 0xbc5c72f5, 0xc544663b, 0x345bfb7e,
    0x768b4329, 0xdccb23c6, 0x68b6edfc, 0x63b8e4f1, 0xcad731dc, 0x10426385, 0x40139722, 0x2084c611,
    0x7d854a24, 0xf8d2bb3d, 0x11aef932, 0x6dc729a1, 0x4b1d9e2f, 0xf3dcb230, 0xec0d8652, 0xd077c1e3,
    0x6c2bb316, 0x99a970b9, 0xfa119448, 0x2247e964, 0xc4a8fc8c, 0x1aa0f03f, 0xd8567d2c, 0xef223390,
    0xc787494e, 0xc1d938d1, 0xfe8ccaa2, 0x3698d40b, 0xcfa6f581, 0x28a57ade, 0x26dab78e, 0xa43fadbf,
    0xe42c3a9d, 0x0d507892, 0x9b6a5fcc, 0x62547e46, 0xc2f68d13, 0xe890d8b8, 0x5e2e39f7, 0xf582c3af,
    0xbe9f5d80, 0x7c69d093, 0xa96fd52d, 0xb3cf2512, 0x3bc8ac99, 0xa710187d, 0x6ee89c63, 0x7bdb3bbb,
    0x09cd2678, 0xf46e5918, 0x01ec9ab7, 0xa8834f9a, 0x65e6956e, 0x7eaaffe6, 0x0821bccf, 0xe6ef15e8,
    0xd9bae79b, 0xce4a6f36, 0xd4ea9f09, 0xd629b07c, 0xaf31a4b2, 0x312a3f23, 0x30c6a594, 0xc035a266,
    0x37744ebc, 0xa6fc82ca, 0xb0e090d0, 0x1533a7d8, 0x4af10498, 0xf741ecda, 0x0e7fcd50, 0x2f1791f6,
    0x8d764dd6, 0x4d43efb0, 0x54ccaa4d, 0xdfe49604, 0xe39ed1b5, 0x1b4c6a88, 0xb8c12c1f, 0x7f466551,
    0x049d5eea, 0x5d018c35, 0x73fa8774, 0x2efb0b41, 0x5ab3671d, 0x5292dbd2, 0x33e91056, 0x136dd647,
    0x8c9ad761, 0x7a37a10c, 0x8e59f814, 0x89eb133c, 0xeecea927, 0x35b761c9, 0xede11ce5, 0x3c7a47b1,
    0x599cd2df, 0x3f55f273, 0x791814ce, 0xbf73c737, 0xea53f7cd, 0x5b5ffdaa, 0x14df3d6f, 0x867844db,
    0x81caaff3, 0x3eb968c4, 0x2c382434, 0x5fc2a340, 0x72161dc3, 0x0cbce225, 0x8b283c49, 0x41ff0d95,
    0x7139a801, 0xde080cb3, 0x9cd8b4e4, 0x906456c1, 0x617bcb84, 0x70d532b6, 0x74486c5c, 0x42d0b857,
};
/* rcon */
/* 0x0224CF64 */
const u32 atermset_rcon[10] = { 0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000,
                                0x20000000, 0x40000000, 0x80000000, 0x1b000000, 0x36000000 };
void (*gAtermNotify)(const Status *status) = NULL; /* sAcCallback */
/* 0x02252528 */
s32 gAtermApResult = 0; /* sAcStatusResult */
/* 0x02252524 */
s32 bInitAtermApNetwork = 0; /* sAcWcmStarted */
/* 0x02252520 */
s32 gMaxApList = 0; /* sAcApCount: room in the list */
/* 0x0225251C */
s32 event_get_ptr = 0; /* sAcEventRead */
/* 0x02252518 */
s32 event_set_ptr = 0; /* sAcEventWrite */
/* 0x02252514 */
BOOL gAtermThreadId = FALSE; /* sAcRunning */
/* 0x022524F4 */
const u8 *atermset_apci_bssid_ptr = NULL; /* sAcSearchBssid */
/* 0x022524F0 */
void *apc_work = NULL; /* sAcWcmBuffer */
/* 0x022524FC */
void *atermset_apci_wmbssdesc = NULL; /* sAcBssDesc */
/* 0x02252510 */
u32 atermset_apci_search_option = 0; /* sAcSearchOption */
/* 0x02252508 */
u32 atermset_apci_connect_option = 0; /* sAcConnectOption */
/* 0x02252504 */
void *atermapc_work = NULL; /* sAcBlock */
/* 0x02252500 */
s32 bDualCfg = 0; /* sAcSecure: the access point asks for our address */
/* 0x022524C0 */
BOOL bAtermApCanceled = FALSE; /* sAcCancel */
/* 0x022524DC */
s32 atermset_apci_state = WCM_OFF; /* sAcWcmState */
void (*gAtermFree)(void *p) = NULL; /* sAcFree */
/* 0x022524E0 */
u8 *gThreadStack = NULL; /* sAcStack */
void *(*gAtermAlloc)(u32 size) = NULL; /* sAcAlloc */
/* 0x02252530 */
Ov03WcmCallback atermset_apci_user_callback = NULL; /* sAcWcmCallback */
/* 0x022524E8 */
s32 gAtermApState = STATE_NONE; /* sAcState */
/* 0x022524E4 */
s32 cbElementData = 0; /* sAcMessageSize */
/* 0x022524B8 */
Ov03WcmConfig *apci_IWConfig = NULL; /* sAcWcmConfig */
/* 0x022524F8 */
const u8 *atermset_apci_essid_ptr = NULL; /* sAcSearchEssid */
/* 0x0225250C */
Ov03BssDesc *ap_list = NULL; /* sAcApList */
/* 0x022524D4 */
BOOL bSO_Startup = FALSE; /* sAcSocStarted */
/* 0x022524CC */
s32 AutoPhase = 0; /* sAcStep */
/* 0x0225037C */
u8 atermset_PADDING[64] = { 0x80 }; /* PADDING of the MD5 */

/* 0x0222ECBC APCi_Notify: the WCM reports the end of an operation */
void atermset_APCi_Notify(Ov03WcmNotice *notice)
{
    if (notice == NULL) {
        return;
    }
    switch (notice->type) {
    case 1: /* started */
        if (notice->result == 0) {
            if (atermset_apci_state == WCM_STOPPING) {
                atermset_apci_state = WCM_IDLE;
                if (atermset_apci_user_callback) {
                    atermset_apci_user_callback(OV03_WCM_STARTED, 0);
                }
            } else if (atermset_apci_state == WCM_SEARCH_STARTING) {
                if (WCM_SearchAsync(atermset_apci_bssid_ptr, atermset_apci_essid_ptr, atermset_apci_search_option) == OV03_WCM_ACCEPTED) {
                    return;
                }
                atermset_apci_state = WCM_IDLE;
                if (atermset_apci_user_callback) {
                    atermset_apci_user_callback(OV03_WCM_FAILED, 0);
                }
            } else if (atermset_apci_state == WCM_CONNECTING) {
                if (WCM_ConnectAsync(atermset_apci_wmbssdesc, atermset_apci_Wep, atermset_apci_connect_option) == OV03_WCM_ACCEPTED) {
                    return;
                }
                atermset_apci_state = WCM_IDLE;
                if (atermset_apci_user_callback) {
                    atermset_apci_user_callback(OV03_WCM_FAILED, 0);
                }
            }
        } else {
            atermset_apci_state = WCM_READY;
            if (atermset_apci_user_callback) {
                atermset_apci_user_callback(OV03_WCM_FAILED, 0);
            }
        }
        break;
    case 3: /* the search has begun */
        if (notice->result == 0) {
            if (atermset_apci_state == WCM_SEARCH_STARTING) {
                atermset_apci_state = WCM_SEARCHING;
                if (atermset_apci_user_callback) {
                    atermset_apci_user_callback(OV03_WCM_SEARCHING, 0);
                }
            }
        } else {
            atermset_apci_state = WCM_IDLE;
            if (atermset_apci_user_callback) {
                atermset_apci_user_callback(OV03_WCM_SEARCH_FAILED, 0);
            }
        }
        break;
    case 5: /* connected */
        if (notice->result == 0) {
            if (atermset_apci_state == WCM_CONNECTING) {
                atermset_apci_state = WCM_CONNECTED;
                if (atermset_apci_user_callback) {
                    atermset_apci_user_callback(OV03_WCM_CONNECTED, 0);
                }
            }
        } else {
            atermset_apci_state = WCM_IDLE;
            if (atermset_apci_user_callback) {
                atermset_apci_user_callback(OV03_WCM_CONNECT_FAILED, 0);
            }
        }
        break;
    case 4: /* the search has ended */
        if (notice->result == 0) {
            if (atermset_apci_state == WCM_STOPPING) {
                atermset_apci_state = WCM_IDLE;
                if (atermset_apci_user_callback) {
                    atermset_apci_user_callback(OV03_WCM_SEARCH_ENDED, 0);
                }
            } else if (atermset_apci_state == WCM_SEARCH_STARTING) {
                if (WCM_SearchAsync(atermset_apci_bssid_ptr, atermset_apci_essid_ptr, atermset_apci_search_option) == OV03_WCM_ACCEPTED) {
                    return;
                }
                atermset_apci_state = WCM_IDLE;
                if (atermset_apci_user_callback) {
                    atermset_apci_user_callback(OV03_WCM_FAILED, 0);
                }
            } else if (atermset_apci_state == WCM_CLEANING_UP) {
                if (WCM_CleanupAsync() == OV03_WCM_ACCEPTED) {
                    return;
                }
                atermset_apci_state = WCM_IDLE;
                if (atermset_apci_user_callback) {
                    atermset_apci_user_callback(OV03_WCM_FAILED, 0);
                }
            } else if (atermset_apci_state == WCM_CONNECTING) {
                if (WCM_ConnectAsync(atermset_apci_wmbssdesc, atermset_apci_Wep, atermset_apci_connect_option) == OV03_WCM_ACCEPTED) {
                    return;
                }
                atermset_apci_state = WCM_IDLE;
                if (atermset_apci_user_callback) {
                    atermset_apci_user_callback(OV03_WCM_FAILED, 0);
                }
            }
        } else {
            atermset_apci_state = WCM_IDLE;
            if (atermset_apci_user_callback) {
                atermset_apci_user_callback(OV03_WCM_END_SEARCH_FAILED, 0);
            }
        }
        break;
    case 6: /* disconnected */
        if (notice->result == 0) {
            if (atermset_apci_state == WCM_STOPPING) {
                atermset_apci_state = WCM_IDLE;
                if (atermset_apci_user_callback) {
                    atermset_apci_user_callback(OV03_WCM_DISCONNECTED, 0);
                }
            } else if (atermset_apci_state == WCM_SEARCH_STARTING) {
                if (WCM_SearchAsync(atermset_apci_bssid_ptr, atermset_apci_essid_ptr, atermset_apci_search_option) == OV03_WCM_ACCEPTED) {
                    return;
                }
                atermset_apci_state = WCM_IDLE;
                if (atermset_apci_user_callback) {
                    atermset_apci_user_callback(OV03_WCM_FAILED, 0);
                }
            } else if (atermset_apci_state == WCM_CLEANING_UP) {
                if (WCM_CleanupAsync() == OV03_WCM_ACCEPTED) {
                    return;
                }
                atermset_apci_state = WCM_IDLE;
                if (atermset_apci_user_callback) {
                    atermset_apci_user_callback(OV03_WCM_FAILED, 0);
                }
            } else if (atermset_apci_state == WCM_CONNECTING) {
                if (WCM_ConnectAsync(atermset_apci_wmbssdesc, atermset_apci_Wep, atermset_apci_connect_option) == OV03_WCM_ACCEPTED) {
                    return;
                }
                atermset_apci_state = WCM_IDLE;
                if (atermset_apci_user_callback) {
                    atermset_apci_user_callback(OV03_WCM_FAILED, 0);
                }
            } else if (atermset_apci_state == WCM_CONNECTED) {
                atermset_apci_state = WCM_IDLE;
            }
        } else {
            atermset_apci_state = WCM_IDLE;
            if (atermset_apci_user_callback) {
                atermset_apci_user_callback(OV03_WCM_DISCONNECT_FAILED, 0);
            }
        }
        break;
    case 2: /* cleaned up */
        if (notice->result == 0) {
            if (atermset_apci_state == WCM_CLEANING_UP) {
                WCM_Finish();
                atermset_apci_state = WCM_OFF;
                if (atermset_apci_user_callback) {
                    atermset_apci_user_callback(OV03_WCM_CLEANED_UP, 0);
                }
            }
        } else {
            atermset_apci_state = WCM_IDLE;
            if (atermset_apci_user_callback) {
                atermset_apci_user_callback(OV03_WCM_FAILED, 0);
            }
        }
        break;
    case 7: /* an access point was found */
        if (atermset_apci_state == WCM_SEARCHING) {
            if (atermset_apci_user_callback) {
                atermset_apci_user_callback(OV03_WCM_FOUND_AP, 0);
            }
        }
        break;
    case 8: /* all channels were searched */
        if (atermset_apci_user_callback) {
            atermset_apci_user_callback(OV03_WCM_SEARCH_AROUND, 0);
        }
        break;
    case 9: /* terminated */
        atermset_apci_state = WCM_OFF;
        if (atermset_apci_user_callback) {
            atermset_apci_user_callback(OV03_WCM_TERMINATED, 0);
        }
        break;
    case 0:
    default:
        if (atermset_apci_user_callback) {
            atermset_apci_user_callback(OV03_WCM_UNKNOWN, 0);
        }
        break;
    }
}

/* 0x0222EC38 APCi_MoveIdleState: stops what is under way; 1 = the WCM took it */
s32 atermset_APCi_MoveIdleState(void)
{
    switch (atermset_apci_state) {
    case WCM_SEARCHING:
        if (WCM_SearchAsync(NULL, NULL, 0) == OV03_WCM_ACCEPTED) {
            break;
        }
        return 0;
    case WCM_CONNECTED:
        if (WCM_DisconnectAsync() == OV03_WCM_ACCEPTED) {
            break;
        }
        return 0;
    case WCM_READY:
        if (WCM_StartupAsync(apci_IWConfig, atermset_APCi_Notify) == OV03_WCM_ACCEPTED) {
            break;
        }
        return 0;
    case WCM_OFF:
    case WCM_CLEANING_UP:
    case WCM_IDLE:
    case WCM_STOPPING:
    case WCM_SEARCH_STARTING:
    case WCM_CONNECTING:
    default:
        return 0;
    }
    return 1;
}

/* 0x0222EBEC APC_GetAPList: copies up to max access points, returns how many there are */
s32 atermset_APC_GetAPList(void *dst, s32 max)
{
    u8 *out = dst;
    s32 i;
    s32 count;

    WCM_LockApList(1);
    count = WCM_CountApList();
    if (count > 0) {
        for (i = 0; i < count; i++, out += sizeof(Ov03BssDesc)) {
            if (i >= max) {
                break;
            }
            MIi_CpuCopy32(WCM_PointApList(i), out, sizeof(Ov03BssDesc));
        }
    }
    WCM_LockApList(0);
    return count;
}

/* 0x0222EAE0 APC_SearchStart: NULL = any */
s32 atermset_APC_SearchStart(const u8 *bssid, const u8 *essid, s32 length, u32 option)
{
    s32 irq = OS_DisableInterrupts();
    s32 i;
    const u8 *src;
    u8 *dst;

    atermset_apci_search_option = option;
    atermset_apci_bssid_ptr = atermset_apci_bssid_buf;
    if (bssid != NULL) {
        src = bssid;
        dst = atermset_apci_bssid_buf;
        for (i = 0; i < 6; i++) {
            *dst++ = *src++;
        }
    } else {
        MI_CpuFill8(atermset_apci_bssid_buf, 0xff, 6);
        atermset_apci_bssid_ptr = WCM_Bssid_Any;
    }
    atermset_apci_essid_ptr = atermset_apci_essid_buf;
    if (essid != NULL && length > 0 && length < 0x20) {
        src = essid;
        dst = atermset_apci_essid_buf;
        for (i = 0; i < length; i++) {
            *dst++ = *src++;
        }
        for (; i < 0x20; i++) {
            atermset_apci_essid_buf[i] = 0;
        }
    } else {
        MI_CpuFill8(atermset_apci_essid_buf, 0xff, 0x20);
        atermset_apci_essid_ptr = WCM_Essid_Any;
    }
    if (atermset_apci_state == WCM_IDLE) {
        /* takes the BSSID's buffer, not the pointer that is set above */
        if (WCM_SearchAsync(atermset_apci_bssid_buf, atermset_apci_essid_ptr, atermset_apci_search_option) == OV03_WCM_ACCEPTED) {
            atermset_apci_state = WCM_SEARCH_STARTING;
            OS_RestoreInterrupts(irq);
            return 1;
        }
    } else {
        if (atermset_APCi_MoveIdleState() == 1) {
            atermset_apci_state = WCM_SEARCH_STARTING;
            OS_RestoreInterrupts(irq);
            return 1;
        }
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

/* 0x0222EAA0 APC_Disconnect */
s32 atermset_APC_Disconnect(void)
{
    s32 irq = OS_DisableInterrupts();

    if (atermset_apci_state == WCM_CONNECTED) {
        if (WCM_DisconnectAsync() == OV03_WCM_ACCEPTED) {
            atermset_apci_state = WCM_STOPPING;
            OS_RestoreInterrupts(irq);
            return 1;
        }
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

/* 0x0222EA38 APC_End */
s32 atermset_APC_End(void)
{
    s32 irq = OS_DisableInterrupts();

    if (atermset_apci_state == WCM_IDLE) {
        if (WCM_CleanupAsync() != OV03_WCM_ACCEPTED) {
            OS_RestoreInterrupts(irq);
            return 0;
        }
        atermset_apci_state = WCM_CLEANING_UP;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    if (atermset_APCi_MoveIdleState() == 1) {
        atermset_apci_state = WCM_CLEANING_UP;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

/* 0x0222E988 APC_Connect */
s32 atermset_APC_Connect(const void *ap, const void *wep, u32 option)
{
    s32 irq = OS_DisableInterrupts();

    atermset_apci_connect_option = option;
    if (wep != NULL) {
        MI_CpuCopy8(wep, atermset_apci_Wep, WEP_DESC_SIZE);
    } else {
        MI_CpuFill8(atermset_apci_Wep, 0, WEP_DESC_SIZE);
    }
    MIi_CpuCopy32(ap, atermset_apci_wmbssdesc, sizeof(Ov03BssDesc));
    if (atermset_APCi_MoveIdleState() == 1) {
        atermset_apci_state = WCM_CONNECTING;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    if (atermset_apci_state == WCM_IDLE) {
        if (WCM_ConnectAsync(atermset_apci_wmbssdesc, atermset_apci_Wep, atermset_apci_connect_option) == OV03_WCM_ACCEPTED) {
            atermset_apci_state = WCM_CONNECTING;
            OS_RestoreInterrupts(irq);
            return 1;
        }
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

/* 0x0222E890 APC_Init: divides the work (WEP key, configuration, the WCM's own work, access point, list) and starts the WCM */
s32 atermset_APC_Init(Ov03WcmCallback callback, void *work, u32 size)
{
    s32 irq = OS_DisableInterrupts();
    u8 *buf = work;

    atermset_apci_Wep = buf;
    apci_IWConfig = (Ov03WcmConfig *)(((u32)buf + 0x63) & ~3);
    apci_IWBuffer = (void *)(((u32)apci_IWConfig + 0x2f) & ~0x1f);
    atermset_apci_wmbssdesc = (void *)(((u32)apci_IWBuffer + OV03_WCM_WORK_SIZE + 0x1f) & ~0x1f);
    apci_IWConfig->apBuffer = (void *)(((u32)atermset_apci_wmbssdesc + 0xdf) & ~0x1f);
    apci_IWConfig->apBufferSize = (s32)(buf + size) - (s32)apci_IWConfig->apBuffer;
    apci_IWConfig->apBufferMode = 0;
    apci_IWConfig->dma = 3;
    atermset_apci_user_callback = callback;
    if (atermset_apci_state == WCM_OFF) {
        if (WCM_Init(apci_IWBuffer, OV03_WCM_WORK_SIZE) != 0) {
            OS_RestoreInterrupts(irq);
            return 0;
        }
        atermset_apci_state = WCM_READY;
    }
    if (atermset_apci_state == WCM_READY) {
        if (WCM_StartupAsync(apci_IWConfig, atermset_APCi_Notify) != OV03_WCM_ACCEPTED) {
            OS_RestoreInterrupts(irq);
            return 0;
        }
        atermset_apci_state = WCM_STOPPING;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

/* 0x0222E884 APC_GetState */
s32 APC_GetState(void)
{
    return atermset_apci_state;
}

/* 0x0222E84C soAlloc, for the socket library */
void *soAlloc(u32 name, s32 size)
{
    void *p;

    if (size > 0) {
        OS_LockMutex(&AllocLock);
        p = gAtermAlloc(size);
        OS_UnlockMutex(&AllocLock);
        return p;
    }
    return NULL;
}

/* 0x0222E81C soFree */
void soFree(u32 name, void *p, s32 size)
{
    if (p != NULL && size > 0) {
        OS_LockMutex(&AllocLock);
        gAtermFree(p);
        OS_UnlockMutex(&AllocLock);
    }
}

/* 0x0222E7E8 AtermApc_InitEventBuf */
void AtermApc_InitEventBuf(void)
{
    s32 irq = OS_DisableInterrupts();
    s32 i;

    event_set_ptr = 0;
    event_get_ptr = 0;
    for (i = 0; i < 4; i++) {
        event_buf[i] = 0;
    }
    OS_RestoreInterrupts(irq);
}

/* 0x0222E7A8 AtermApc_GetEvent: 0 = none */
s32 AtermApc_GetEvent(void)
{
    s32 event;
    s32 read;
    s32 irq;

    irq = OS_DisableInterrupts();
    read = event_get_ptr;
    if (event_set_ptr == read) {
        event = 0;
    } else {
        event = event_buf[read];
        read++;
        event_get_ptr = read;
        if (read >= 4) {
            event_get_ptr = 0;
        }
    }
    OS_RestoreInterrupts(irq);
    return event;
}

/* 0x0222E76C AtermApc_callback: keeps the event, unless the ring is full */
void AtermApc_callback(s32 event, s32 param)
{
    s32 read;
    s32 write;
    s32 next;

    read = event_get_ptr;
    write = event_set_ptr;
    next = write + 1;
    if (next == read) {
        return;
    }
    if (write == read + 3) {
        return;
    }
    event_buf[write] = event;
    event_set_ptr = next;
    if (next >= 4) {
        event_set_ptr = 0;
    }
}

/* 0x0222E760 alarmCallback */
void atermset_alarmCallback(s32 event)
{
    AtermApc_callback(event, 0);
}

/* 0x0222E698 InitAtermApcNetwork: starts the WCM with room for the access points and waits for it. The round-ups are done in 64 bits
   as in the public version: the ROM adds 0x1f from a register (0222E6D2, 0222E6E2), a 32 bit sum takes #0x1f */
s32 InitAtermApcNetwork(s32 apCount)
{
    s32 waiting;
    s32 result;
    s32 event;
    s32 size;
    u32 workSize;

    waiting = 1;
    gMaxApList = apCount;
    AtermApc_InitEventBuf();
    size = apCount * 0xd0;
    atermapc_work = gAtermAlloc(size + 0x24d0 + apCount * sizeof(Ov03BssDesc));
    if (atermapc_work == NULL) {
        return RESULT_NO_MEMORY;
    }
    apc_work = (void *)(((unsigned long long)(u32)atermapc_work + 0x1f) & ~0x1f);
    workSize = size + 0x2490;
    ap_list = (Ov03BssDesc *)(((unsigned long long)(u32)apc_work + workSize + 0x1f) & ~0x1f);
    if (atermset_APC_Init(AtermApc_callback, apc_work, workSize) == 0) {
        return RESULT_WIRELESS;
    }
    do {
        OS_Sleep(10);
        while ((event = AtermApc_GetEvent()) != 0) {
            if (event == OV03_WCM_SEARCH_AROUND || event == OV03_WCM_FOUND_AP) {
            } else if (event == OV03_WCM_STARTED) {
                waiting = 0;
                result = RESULT_OK;
            } else {
                waiting = 0;
                result = RESULT_WIRELESS;
            }
        }
    } while (waiting);
    return result;
}

/* 0x0222E638 FreeAtermApcNetwork */
s32 FreeAtermApcNetwork(void)
{
    s32 stop;
    s32 waiting;
    s32 event;

    waiting = 1;
    if (atermset_APC_End() != 0) {
        stop = 0;
        do {
            OS_Sleep(10);
            event = AtermApc_GetEvent();
            while (event != 0) {
                switch (event) {
                case OV03_WCM_SEARCH_AROUND:
                case OV03_WCM_FOUND_AP:
                    break;
                case OV03_WCM_CLEANED_UP:
                    waiting = stop;
                    break;
                default:
                    waiting = stop;
                    break;
                }
                event = AtermApc_GetEvent();
            }
        } while (waiting != 0);
    }
    if (atermapc_work != NULL) {
        gAtermFree(atermapc_work);
        atermapc_work = NULL;
    }
    return RESULT_OK;
}

/* 0x0222E4E4 ConnectAP: joins the access point without a key and starts the sockets */
s32 atermset_ConnectAP(void)
{
    s32 waiting = 1;
    s32 result = RESULT_WIRELESS;
    Ov03BssDesc *ap = &ap_list[gAPId];
    Ov03Alarm alarm;
    s32 event;

    if (ap == NULL) {
        return 0;
    }
    if (atermset_APC_Connect(ap, NULL, CONNECT_OPTION) == 0) {
        return RESULT_WIRELESS;
    }
    OS_CreateAlarm(&alarm);
    OS_SetAlarm(&alarm, 0x3fec42, atermset_alarmCallback, ALARM_CONNECT);
    do {
        if (atermset_GetTickCount() >= gAtermApTimeout) {
            result = RESULT_SCAN_TIMEOUT;
            break;
        }
        if (bAtermApCanceled != 0) {
            result = RESULT_CANCELLED;
            break;
        }
        OS_Sleep(10);
        while ((event = AtermApc_GetEvent()) != 0) {
            switch (event) {
            case OV03_WCM_SEARCH_AROUND:
            case OV03_WCM_FOUND_AP:
            case ALARM_CONNECT:
            case ALARM_SCAN:
                break;
            case OV03_WCM_CONNECTED:
                waiting = 0;
                result = RESULT_OK;
                break;
            case OV03_WCM_CONNECT_FAILED:
                if (bAtermApCanceled != 0) {
                    waiting = 0;
                    result = RESULT_CANCELLED;
                } else if (atermset_APC_Connect(ap, NULL, CONNECT_OPTION) == 0) {
                    return result;
                }
                break;
            default:
                waiting = 0;
                break;
            }
        }
    } while (waiting);
    OS_CancelAlarm(&alarm);
    while (AtermApc_GetEvent() != 0) {
    }
    if (result > 0) {
        bApConnect = 1;
        if (SOC_Startup(&AtermSOConfig) < 0) {
            result = RESULT_WIRELESS;
        } else {
            bSO_Startup = 1;
        }
    }
    return result;
}

/* 0x0222E47C DisconnectAP */
void DisconnectAP(void)
{
    s32 stop;
    s32 waiting = 1;
    s32 event;

    if (bApConnect != 0) {
        if (atermset_APC_Disconnect() != 0) {
            stop = 0;
            do {
                OS_Sleep(10);
                event = AtermApc_GetEvent();
                while (event != 0) {
                    switch (event) {
                    case OV03_WCM_SEARCH_AROUND:
                    case OV03_WCM_FOUND_AP:
                        break;
                    case OV03_WCM_DISCONNECTED:
                        waiting = stop;
                        break;
                    default:
                        waiting = stop;
                        break;
                    }
                    event = AtermApc_GetEvent();
                }
            } while (waiting != 0);
        }
        bApConnect = 0;
    }
    if (bSO_Startup != 0) {
        bSO_Startup = 0;
        SOC_Cleanup();
    }
}

/* 0x0222E2A8 CheckAccessPoint: looks for the access point that has opened its setup: one that had a key in the scan before and has none
   now, or else a new one named ******. 1 = found, its number in *index */
s32 CheckAccessPoint(const ScanList *now, const ScanList *before, s32 *index)
{
    u8 ssid[0x22];
    u8 name[0x22];
    const ScanEntry *entry;
    const ScanEntry *old;
    u32 j;
    s32 found;
    s32 result;
    s32 inNow;
    s32 inOld;
    u32 count;
    u32 length;
    u32 i;

    found = 0;
    result = 0;
    entry = now->entries;
    old = before->entries;
    for (i = 0; i < now->count; i++) {
        __clear(ssid, sizeof(ssid));
        memcpy(ssid, entry->ssid, 0x20);
        ssid[entry->ssidLength] = 0;
        /* the ROM reads the length only when the list is not empty (0222E2FE, 0222E300) */
        j = 0;
        count = before->count;
        if (j < count) {
            length = entry->ssidLength;
            do {
                if (length == 0 || length > 0x20) {
                    break;
                }
                if (length == 1 && (entry->ssid[0] == 0 || entry->ssid[0] == ' ')) {
                    break;
                }
                /* only 4 of the 6 bytes of the address */
                if (memcmp(ssid, old->ssid, strlen(ssid)) == 0 && memcmp(&entry->bssid, &old->bssid, 4) == 0 &&
                    entry->privacy != old->privacy && entry->privacy == 0) {
                    found = 1;
                    break;
                }
                old++;
                j++;
            } while (j < count);
        }
        if (found) {
            break;
        }
        entry++;
        old = before->entries;
    }
    if (!found) {
        __clear(name, sizeof(name));
        inNow = 0;
        inOld = 0;
        entry = now->entries;
        old = before->entries;
        for (j = 0; j < before->count; j++) {
            memcpy(name, old->ssid, 0x20);
            name[old->ssidLength] = 0;
            if (memcmp(name, gszStealth, strlen(gszStealth)) == 0 && old->privacy == 0) {
                inOld = 1;
                break;
            }
            old++;
        }
        for (i = 0; i < now->count; i++) {
            memcpy(name, entry->ssid, 0x20);
            name[entry->ssidLength] = 0;
            if (strlen(name) == strlen(gszStealth) &&
                memcmp(name, gszStealth, strlen(gszStealth)) == 0 && entry->privacy == 0) {
                inNow = 1;
                break;
            }
            entry++;
        }
        if (inNow && !inOld) {
            found = 1;
        }
    }
    if (found) {
        *index = i;
        result = 1;
    }
    return result;
}

/* 0x0222DFBC ScanAP: scans until an access point opens its setup */
s32 ScanAP(void)
{
    s32 result = RESULT_NO_MEMORY;
    s32 round;
    s32 i;
    s32 count;
    u32 size;
    ScanList *list;
    ScanList *before = NULL;
    Ov03BssDesc *desc;
    s32 index = 0;
    s32 found;
    s32 waiting;
    s32 event;
    s32 n;
    ScanEntry *entry;
    u8 text[0x20];
    Ov03Alarm alarm;

    size = gMaxApList * sizeof(ScanEntry) + sizeof(ScanList);
    list = Calloc(1, size);
    if (list == NULL) {
        goto end;
    }
    before = Calloc(1, size);
    if (before == NULL) {
        goto end;
    }
    for (round = 0; round < 30 && bAtermApCanceled == 0; round++) {
        if (atermset_GetTickCount() >= gAtermApTimeout) {
            break;
        }
        if (atermset_APC_SearchStart(NULL, NULL, 0, SEARCH_OPTION) == 0) {
            result = RESULT_WIRELESS;
            goto end;
        }
        OS_CreateAlarm(&alarm);
        OS_SetAlarm(&alarm, 0xffb10, atermset_alarmCallback, ALARM_SCAN);
        waiting = 1;
        found = 0;
        while (waiting) {
            OS_Sleep(10);
            if (atermset_GetTickCount() >= gAtermApTimeout) {
                break;
            }
            if (bAtermApCanceled != 0) {
                break;
            }
            while ((event = AtermApc_GetEvent()) != 0) {
                switch (event) {
                case OV03_WCM_SEARCH_AROUND:
                case OV03_WCM_SEARCHING:
                case ALARM_CONNECT:
                    break;
                case ALARM_SCAN:
                    waiting = 0;
                    break;
                case OV03_WCM_FOUND_AP:
                    n = atermset_APC_GetAPList(ap_list, gMaxApList);
                    if (n > found) {
                        found = n;
                        OS_CancelAlarm(&alarm);
                        OS_SetAlarm(&alarm, 0xffb10, atermset_alarmCallback, ALARM_SCAN);
                    }
                    break;
                case OV03_WCM_SEARCH_ENDED:
                    waiting = 0;
                    break;
                case 0:
                case OV03_WCM_UNKNOWN:
                case OV03_WCM_FAILED:
                case OV03_WCM_TERMINATED:
                case OV03_WCM_STARTED:
                case 7:
                case OV03_WCM_SEARCH_FAILED:
                case OV03_WCM_END_SEARCH_FAILED:
                case OV03_WCM_CONNECTED:
                case OV03_WCM_CONNECT_FAILED:
                case OV03_WCM_DISCONNECTED:
                case OV03_WCM_DISCONNECT_FAILED:
                case 16:
                case 17:
                default:
                    waiting = 0;
                    break;
                }
            }
        }
        OS_CancelAlarm(&alarm);
        while (AtermApc_GetEvent() != 0) {
        }
        if (bAtermApCanceled != 0) {
            break;
        }
        count = 0;
        if (found >= gMaxApList) {
            result = RESULT_TOO_MANY_APS;
            goto end;
        }
        for (i = 0, desc = ap_list; i < found; i++, desc++) {
            memcpy(list->entries[count].ssid, desc->ssid, 0x20);
            list->entries[count].ssidLength = desc->ssidLength;
            list->entries[count].ssid[desc->ssidLength] = 0;
            list->entries[count].privacy = (desc->capaInfo & 0x10) ? 1 : 0;
            __memcpy(&list->entries[count].bssid, desc->bssid, sizeof(Mac));
            count++;
        }
        list->count = found;
        if (gAtermApState != STATE_SCANNING && CheckAccessPoint(list, before, &index) != 0) {
            entry = &list->entries[index];
            gAPId = index;
            strcpy(gAPSSID, entry->ssid);
            __memcpy(&gAPMac, &entry->bssid, sizeof(Mac));
            PutMac(text, (s8 *)gAPMac.b);
            break;
        }
        memcpy(before, list, size);
        gAtermApState = STATE_SCANNED;
        SendNotify();
    }
    if (round >= 30 || atermset_GetTickCount() > gAtermApTimeout) {
        result = RESULT_SCAN_TIMEOUT;
    } else if (bAtermApCanceled != 0) {
        result = RESULT_CANCELLED;
    } else {
        result = RESULT_OK;
    }
end:
    if (list != NULL) {
        atermset_Free(list);
    }
    if (before != NULL) {
        atermset_Free(before);
    }
    return result;
}

/* 0x0222DF9C SendFrameViaInterface */
s32 SendFrameViaInterface(s32 sock, const Ov03SockAddr *to, const u8 *ownAddress, const void *data, s32 length)
{
    s32 result = SOC_SendTo(sock, data, length, 0, to);

    if (result >= 0) {
        return result;
    }
    return RESULT_HELLO_TIMEOUT;
}

/* 0x0222DF58 SendBroadcast */
s32 SendBroadcast(s32 sock, const void *data, s32 length)
{
    Ov03SockAddr to;
    u8 ownAddress[4];

    to.len = sizeof(to);
    to.family = 2;
    to.addr = -1;
    to.port = ATERM_PORT;
    SOC_U32to4U8(SOCL_GetHostID(), ownAddress);
    return SendFrameViaInterface(sock, &to, ownAddress, data, length);
}

/* 0x0222DF4C SendFrame: answers with a broadcast */
s32 SendFrame(s32 sock, const Ov03SockAddr *from, const void *data, s32 length)
{
    return SendBroadcast(sock, data, length);
}

/* A packet is a type, the length of its message, two unknown bytes, the message and the sum of all bytes before it. A message is a head of
   8 bytes, first the length of the items behind it, and the items: type, length and data, filled up so that the next item starts
   at a multiple of 8. All numbers are big endian */

/* 0x0222DEDC GetFrameData: the message of a packet, NULL = wrong sum */
const u8 *GetFrameData(const u8 *packet, u32 *type, u32 *length)
{
    u32 sum;
    const u8 *end;
    const u8 *cur;

    sum = 0;
    *type = SWAP16(*(u16 *)packet);
    *length = SWAP16(*(u16 *)(packet + 2));
    end = packet + 6 + *length;
    cur = packet;
    while (cur < end) {
        sum += *cur;
        cur++;
    }
    if ((u16)sum != SWAP16(*(u16 *)end)) {
        return NULL;
    }
    return packet + 6;
}

/* 0x0222DE88 GetElementData: the data of the next item, NULL = no more */
const u8 *GetElementData(const u8 **cursor, const u8 *end, u32 *type, u32 *length)
{
    const u8 *cur;

    cur = *cursor;
    if (cur >= end) {
        return NULL;
    }
    *type = SWAP16(*(u16 *)cur);
    *length = SWAP16(*(u16 *)(cur + 2));
    cur += 4;
    *cursor = cur + (((*length + 11) & ~7) - 4);
    return cur;
}

/* 0x0222DE50 GetFirstElement */
const u8 *GetFirstElement(const u8 *message, u32 *type, u32 *length)
{
    const u8 *cursor;

    cursor = message + 8;
    return GetElementData(&cursor, cursor + SWAP16(*(u16 *)message), type, length);
}

/* 0x0222DD8C SetFrameData: makes a packet of a message, encrypted if there is a key; returns its size */
s32 SetFrameData(u8 *out, s32 type, u8 *message, s32 length, const u8 *key)
{
    u8 *p = out;
    u32 sum = 0;
    u8 *cur;

    message[0] = 0;
    message[1] = 0;
    message[2] = 0;
    message[3] = 0;
    message[4] = 0;
    message[5] = 0;
    message[6] = 0;
    message[7] = 0;
    *(u16 *)message = SWAP16((u16)(length - 8));
    if (key != NULL) {
        keywrap_encrypt(out + 6, message, length, key, 0x10);
        length += 8;
    } else {
        memcpy(out + 6, message, length);
    }
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[3] = 0;
    out[4] = 0;
    out[5] = 0;
    *(u16 *)out = SWAP16((u16)type);
    *(u16 *)(out + 2) = SWAP16((u16)length);
    p += 6;
    p += length;
    for (cur = out; cur < p; cur++) {
        sum += *cur;
    }
    *(u16 *)p = SWAP16((u16)sum);
    p += 2;
    return p - out;
}

/* 0x0222DD24 SetElementData: writes an item, returns where the next one goes */
u8 *SetElementData(u8 *out, s32 type, const void *data, s32 length)
{
    s32 size;

    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[3] = 0;
    *(u16 *)out = SWAP16((u16)type);
    size = ((length + 11) & ~7) - 4;
    *(u16 *)(out + 2) = SWAP16((u16)length);
    out = out + 4;
    memset(out, 0, size);
    memcpy(out, data, length);
    out = out + size;
    return out;
}

/* 0x0222DCF8 SetSingleElement: a message of one item; returns its size */
s32 SetSingleElement(u8 *out, s32 type, const void *data, s32 length)
{
    u32 size;

    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[3] = 0;
    out[4] = 0;
    out[5] = 0;
    out[6] = 0;
    out[7] = 0;
    size = SetElementData(out + 8, type, data, length) - out;
    *(u16 *)out = size - 8;
    return size;
}

/* 0x0222DC18 IsSearchCommand: 1 = the packet is the access point's hello */
s32 IsSearchCommand(const u8 *packet, s32 *secure)
{
    u32 type;
    u32 length;
    u32 itemType;
    u32 itemLength;
    const u8 *cursor;
    const u8 *end;
    s32 mode;
    s32 count;
    s32 version;
    const u8 *data;

    cursor = GetFrameData(packet, &type, &length);
    version = 0;
    mode = 0;
    count = 0;
    if (cursor == NULL) {
        return 0;
    }
    if (type != 1) {
        return 0;
    }
    end = cursor + length;
    cursor = cursor + 8;
    data = GetElementData(&cursor, end, &itemType, &itemLength);
    while (data != NULL) {
        switch (itemType) {
        case ITEM_VERSION:
            version = SWAP16(*(u16 *)data);
            break;
        case ITEM_MODE:
            mode = SWAP16(*(u16 *)data);
            break;
        case ITEM_SECURE:
            count = SWAP16(*(u16 *)data);
            break;
        }
        data = GetElementData(&cursor, end, &itemType, &itemLength);
    }
    if (version != 1 || mode != 1) {
        return 0;
    }
    if (count >= 1) {
        *secure = 1;
    } else {
        *secure = 0;
    }
    return 1;
}

/* 0x0222DBB8 GetCommandElement: the message of a packet of this type, decrypted if there is a key; returns its length, 0 = another one */
s32 GetCommandElement(const u8 *packet, s32 type, u8 *out, const u8 *key)
{
    u32 packetType;
    u32 length;
    const u8 *message;

    message = GetFrameData(packet, &packetType, &length);
    if (message == NULL) {
        return 0;
    }
    if (packetType != type) {
        return 0;
    }
    if (key != NULL) {
        keywrap_decrypt((Block *)out, (Block *)message, length, key, 0x10);
        length -= 8;
    } else {
        memcpy(out, message, length);
    }
    return length;
}

/* 0x0222DB14 SetSearchRes: our hello; returns the size of the packet */
s32 SetSearchRes(u8 *out)
{
    u8 *end;
    u16 version = 0x100;
    u8 id[7] = { 6, 0, 1, 2, 3, 4, 5 };

    end = SetElementData(lpElementData, ITEM_VERSION, &version, 2);
    end = SetElementData(end, ITEM_MODE, &version, 2);
    if (bDualCfg != 0) {
        end = SetElementData(end, ITEM_SECURE, &version, 2);
    }
    end = SetElementData(end, ITEM_ID, id, 7);
    if (bDualCfg != 0) {
        end = SetElementData(end, ITEM_MAC, &btAdapterMAC, 6);
    }
    return SetFrameData(out, 2, ElementData, end - lpElementData + 8, NULL);
}

/* 0x0222DB04 GetAdapterMac */
s32 GetAdapterMac(Mac *mac)
{
    OS_GetMacAddress(mac->b);
    return 1;
}

static inline void CopyTag(Tag *dst, const char *src)
{
    u8 *d = dst->b;
    const u8 *s = (const u8 *)src;

    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

static inline void CopyMac(Mac *dst, const Mac *src)
{
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;

    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
}

/* 0x0222D9E8 GetMacEncKey: makes the key of the first messages */
s32 GetMacEncKey(FirstKey *key, const Ov03SockAddr *from)
{
    Mac ap;
    Mac own;
    u8 ownText[0x20];
    u8 apText[0x20];

    CopyTag(&key->tag, "WARP");
    CopyMac(&ap, &gAPMac);
    ap.b[0] &= 0xfd;
    GetAdapterMac(&own);
    CopyMac(&btAdapterMAC, &own);
    if (memcmp(&ap, &own, 6) <= 0) {
        CopyMac(&key->first, &own);
        CopyMac(&key->second, &ap);
    } else {
        CopyMac(&key->first, &ap);
        CopyMac(&key->second, &own);
    }
    if (bDebug != 0) { /* for a print that is left out */
        PutMac(ownText, (s8 *)own.b);
        PutMac(apText, (s8 *)ap.b);
    }
    return 1;
}

/* 0x0222D81C GetWLanSetElement: takes the settings out of a message; 1 = there was a name */
s32 GetWLanSetElement(const u8 *message)
{
    const u8 *cursor;
    u32 type;
    u32 length;
    const u8 *end;
    s32 found;
    const u8 *data;
    u8 *text;
    s32 i;
    u16 value;

    cursor = message + 8;
    found = 0;
    end = cursor + SWAP16(*(u16 *)message);
    while ((data = GetElementData(&cursor, end, &type, &length)) != NULL) {
        switch (type) {
        case ITEM_SSID:
            __clear(AutoProfile.ssid, sizeof(AutoProfile.ssid));
            memcpy(AutoProfile.ssid, data, length);
            found = 1;
            break;
        case ITEM_SECURITY:
            AutoProfile.security = SWAP16(*(u16 *)data);
            break;
        case ITEM_KEY_TYPE:
            value = SWAP16(*(u16 *)data);
            for (i = 0; i < 4; i++) {
                AutoProfile.keys[i].type = value;
            }
            break;
        case ITEM_KEY_LENGTH:
            value = SWAP16(*(u16 *)data);
            for (i = 0; i < 4; i++) {
                AutoProfile.keys[i].length = value;
            }
            break;
        case ITEM_KEY_COUNT:
            AutoProfile.keyCount = SWAP16(*(u16 *)data);
            break;
        case ITEM_KEY0:
        case ITEM_KEY1:
        case ITEM_KEY2:
        case ITEM_KEY3:
            memset(AutoProfile.keys[type - ITEM_KEY0].text, 0, sizeof(AutoProfile.keys[0].text));
            if (AutoProfile.keys[0].type == 1) {
                text = AutoProfile.keys[type - ITEM_KEY0].text;
                for (i = 0; i < (s32)length; i++) {
                    text += PutHex(text, *data++);
                }
            } else {
                memcpy(AutoProfile.keys[type - ITEM_KEY0].text, data, length);
            }
            break;
        case ITEM_PASSPHRASE:
            __clear(AutoProfile.passphrase, sizeof(AutoProfile.passphrase));
            memcpy(AutoProfile.passphrase, data, length);
            break;
        }
    }
    return found;
}

/* 0x0222D74C AsciiToHex: hex digits to bytes; 0 = another character */
s32 AsciiToHex(u8 *out, const s8 *text, s32 length)
{
    s32 i;
    s32 value;
    s32 c;

    value = 0;
    for (i = 0; i < length; i++) {
        c = text[i];
        switch (c) {
        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            value += c - '0';
            break;
        case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
            value += c - 'a' + 10;
            break;
        case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
            value += c - 'A' + 10;
            break;
        default:
            return 0;
        }
        if (i % 2 == 0) {
            value <<= 4;
        } else {
            out[i / 2] = value;
            value = 0;
        }
    }
    return 1;
}

/* 0x0222D5B8 StoreNetParam: turns the settings into the result. A WEP key is 5, 13 or 16 characters or twice as many hex digits */
s32 StoreNetParam(void)
{
    u8 text[0x21];
    s32 result;
    s32 i;

    result = RESULT_OK;
    strcpy(gAtermApConfigParam.ssid, AutoProfile.ssid);
    switch (AutoProfile.security) {
    case 0:
        gAtermApConfigParam.security = 0;
        break;
    case 1:
        if (AutoProfile.keyCount == 0) {
            result = RESULT_BAD_KEY;
            break;
        }
        gAtermApConfigParam.keyCount = AutoProfile.keyCount;
        for (i = 0; i < 4; i++) {
            u8 *key = text;

            memcpy(key, AutoProfile.keys[i].text, 0x20);
            key[0x20] = 0;
            switch (strlen(key)) {
            case 0:
                break;
            case 5:
                gAtermApConfigParam.security = 1;
                __memcpy(gAtermApConfigParam.keys[i], key, 5);
                break;
            case 10:
                gAtermApConfigParam.security = 1;
                AsciiToHex(gAtermApConfigParam.keys[i], (s8 *)key, 10);
                break;
            case 13:
                gAtermApConfigParam.security = 2;
                __memcpy(gAtermApConfigParam.keys[i], key, 13);
                break;
            case 26:
                gAtermApConfigParam.security = 2;
                AsciiToHex(gAtermApConfigParam.keys[i], (s8 *)key, 26);
                break;
            case 16:
                gAtermApConfigParam.security = 3;
                __memcpy(gAtermApConfigParam.keys[i], key, 16);
                break;
            case 32:
                gAtermApConfigParam.security = 3;
                AsciiToHex(gAtermApConfigParam.keys[i], (s8 *)key, 32);
                break;
            default:
                result = RESULT_BAD_KEY;
                break;
            }
        }
        break;
    case 2:
        gAtermApConfigParam.security = 4;
        __memcpy(gAtermApConfigParam.passphrase, AutoProfile.passphrase, 0x40);
        break;
    case 3:
        gAtermApConfigParam.security = 5;
        __memcpy(gAtermApConfigParam.passphrase, AutoProfile.passphrase, 0x40);
        break;
    default:
        result = RESULT_BAD_KEY;
        break;
    }
    return result;
}

/* 0x0222D19C AutoConfigThreadEx: the setup, step by step */
s32 AutoConfigThreadEx(void)
{
    s32 result;
    s32 retry;
    s32 done;
    s32 sock;
    u32 time;
    const u8 *data;
    Ov03SockAddr addr;
    Ov03SockAddr from;
    u32 type;
    u32 length;
    u32 now;

    sock = 0;
    result = RESULT_FAILED;
    time = 0;
    retry = 0;
    done = 0;
    AutoPhase = STEP_SCAN;
    while (!done && !bAtermApCanceled) {
        OS_Sleep(500);
        switch (AutoPhase) {
        case 0:
            break;
        case STEP_SCAN:
            result = ScanAP();
            if (result != RESULT_OK) {
                done = 1;
                break;
            }
            gAtermApState = STATE_FOUND;
            SendNotify();
            AutoPhase = STEP_CONNECT;
            break;
        case STEP_CONNECT:
            result = atermset_ConnectAP();
            if (result != RESULT_OK) {
                done = 1;
                break;
            }
            AutoPhase = STEP_OPEN_SOCKET;
            break;
        case STEP_OPEN_SOCKET:
            sock = SOC_Socket(2, 2, 0);
            if (sock < 0) {
                result = RESULT_WIRELESS;
                done = 1;
                break;
            }
            __clear(&addr, sizeof(addr));
            addr.len = sizeof(addr);
            addr.family = 2;
            addr.port = ATERM_PORT;
            addr.addr = 0;
            result = SOC_Bind(sock, &addr);
            if (result < 0) {
                result = RESULT_WIRELESS;
                done = 1;
                break;
            }
            AutoPhase = STEP_WAIT_HELLO;
            break;
        case STEP_WAIT_HELLO:
            if (atermset_GetTickCount() >= gAtermApTimeout) {
                SOC_Close(sock);
                result = RESULT_SCAN_TIMEOUT;
                done = 1;
                break;
            }
            from.len = sizeof(from);
            GetMacEncKey((FirstKey *)aMacEncKey, &from);
            if (SOC_RecvFrom(sock, FrameData, PACKET_SIZE, 4, &from) > 0) {
                if (IsSearchCommand(FrameData, &bDualCfg) != 0) {
                    gAtermApTimeout = atermset_GetTickCount() + 30000;
                    AutoPhase = STEP_SEND_HELLO;
                    gAtermApState = STATE_HELLO;
                    SendNotify();
                }
            }
            break;
        case STEP_SEND_HELLO:
            cbFrameData = SetSearchRes(FrameData);
            SendFrame(sock, &from, FrameData, cbFrameData);
            time = atermset_GetTickCount();
            AutoPhase = STEP_WAIT_SESSION_KEY;
            break;
        case STEP_WAIT_SESSION_KEY:
            if (atermset_GetTickCount() >= gAtermApTimeout) {
                SOC_Close(sock);
                result = RESULT_HELLO_TIMEOUT;
                done = 1;
                break;
            }
            if (SOC_RecvFrom(sock, FrameData, PACKET_SIZE, 4, &from) > 0 &&
                GetCommandElement(FrameData, 3, ElementData, aMacEncKey) != 0) {
                data = GetFirstElement(ElementData, &type, &length);
                if (type == 0x101) {
                    now = atermset_GetTickCount();
                    *(Block *)aKeySource = *(const Block *)data;
                    MD5Encode(aKeySource + 8, &now, sizeof(now));
                    retry = 0;
                    AutoPhase = STEP_SEND_SETTINGS_REQUEST;
                    gAtermApState = STATE_KEY;
                    gAtermApTimeout = NO_DEADLINE;
                    SendNotify();
                }
            } else if (atermset_GetTickCount() >= time + 1000) {
                AutoPhase = STEP_SEND_HELLO;
            }
            break;
        case STEP_SEND_SETTINGS_REQUEST:
            cbElementData = SetSingleElement(ElementData, 0x102, aKeySource + 8, 8);
            cbFrameData = SetFrameData(FrameData, 4, ElementData, cbElementData, aMacEncKey);
            SendFrame(sock, &from, FrameData, cbFrameData);
            time = atermset_GetTickCount();
            __clear(&AutoProfile, sizeof(AutoProfile));
            AutoPhase = STEP_WAIT_SETTINGS;
            break;
        case STEP_WAIT_SETTINGS:
            if (SOC_RecvFrom(sock, FrameData, PACKET_SIZE, 4, &from) > 0) {
                cbElementData = GetCommandElement(FrameData, 5, ElementData, aKeySource);
                if (cbElementData != 0 && GetWLanSetElement(ElementData) != 0) {
                    if ((s8)AutoProfile.ssid[0] != 0) {
                        btAutoResult = 1;
                    } else {
                        btAutoResult = 0;
                    }
                    retry = 0;
                    AutoPhase = STEP_SEND_END;
                    break;
                }
            }
            if (atermset_GetTickCount() >= time + 1000) {
                if (++retry >= 10) {
                    SOC_Close(sock);
                    result = RESULT_WIRELESS;
                    done = 1;
                } else {
                    AutoPhase = STEP_SEND_SETTINGS_REQUEST;
                }
            }
            break;
        case STEP_SEND_END:
            cbElementData = SetSingleElement(ElementData, 0x301, &btAutoResult, 1);
            cbFrameData = SetFrameData(FrameData, 6, ElementData, cbElementData, aKeySource);
            if (APC_GetState() != WCM_CONNECTED) {
                time = atermset_GetTickCount() + 1000;
                retry = 10;
                AutoPhase = STEP_WAIT_END;
                break;
            }
            SendFrame(sock, &from, FrameData, cbFrameData);
            time = atermset_GetTickCount();
            AutoPhase = STEP_WAIT_END;
            break;
        case STEP_WAIT_END:
            if (atermset_GetTickCount() < time + 1000) {
                break;
            }
            if (++retry >= 10) {
                done = 1;
                result = StoreNetParam();
            } else {
                AutoPhase = STEP_SEND_END;
            }
            break;
        }
    }
    if (sock != 0) {
        SOC_Close(sock);
    }
    if (bAtermApCanceled) {
        result = RESULT_CANCELLED;
    }
    return result;
}

/* 0x0222D15C AutoConfigThread */
void AutoConfigThread(void *arg)
{
    s32 result;

    result = AutoConfigThreadEx();
    gAtermApResult = result;
    DisconnectAP();
    if (result == RESULT_OK) {
        gAtermApState = STATE_DONE;
    } else {
        gAtermApState = STATE_FAILED;
    }
    gAtermApTimeout = NO_DEADLINE;
    SendNotify();
}

/* AES key wrap, RFC 3394 */
#define SWAP64(x)                            \
    ((((x) & 0x00000000000000ffULL) << 56) | \
     (((x) & 0x000000000000ff00ULL) << 40) | \
     (((x) & 0x0000000000ff0000ULL) << 24) | \
     (((x) & 0x00000000ff000000ULL) << 8) |  \
     (((x) & 0x000000ff00000000ULL) >> 8) |  \
     (((x) & 0x0000ff0000000000ULL) >> 24) | \
     (((x) & 0x00ff000000000000ULL) >> 40) | \
     (((x) & 0xff00000000000000ULL) >> 56))

/* 0x0222CF50 keywrap_encrypt: 0 = wrong length */
s32 keywrap_encrypt(u8 *out, const u8 *in, u32 length, const u8 *key, u32 keyLength)
{
    unsigned long long t;
    u32 iv[2];
    u8 a[8];
    Block r;
    u32 rk[81];
    unsigned long long count;
    s32 i;
    s32 j;
    s32 n;
    s32 rounds;

    iv[0] = 0xa6a6a6a6;
    iv[1] = 0xa6a6a6a6;
    if ((length & 7) != 0 || (keyLength & 7) != 0) {
        return 0;
    }
    n = length >> 3;
    if (n < 2) {
        return 0;
    }
    rounds = rijndaelKeySetupEnc(rk, key, keyLength << 3);
    memcpy(out + 8, in, length);
    __memcpy(a, iv, 8);
    for (j = 0; j < 6; j++) {
        for (i = 1; i <= n; i++) {
            __memcpy(&r, out + i * sizeof(r), sizeof(r));
            rijndaelEncrypt(rk, rounds, a, a);
            count = (unsigned long long)n * j + i;
            t = SWAP64(count);
            aeskw_xor64(a, (u8 *)&t, a);
            __memcpy(out + i * sizeof(r), &r, sizeof(r));
        }
    }
    __memcpy(out, a, 8);
    return 1;
}

/* 0x0222CD5C keywrap_decrypt: 0 = wrong length or wrong key */
s32 keywrap_decrypt(Block *out, Block *in, u32 length, const u8 *key, u32 keyLength)
{
    unsigned long long t;
    u32 iv[2];
    u8 a[8];
    Block r;
    u32 rk[81];
    unsigned long long count;
    s32 i;
    s32 j;
    s32 n;
    s32 rounds;
    s32 ok;

    ok = 1;
    iv[0] = 0xa6a6a6a6;
    iv[1] = 0xa6a6a6a6;
    if ((length & 7) != 0 || (keyLength & 7) != 0) {
        return 0;
    }
    n = (length - 1) >> 3;
    if (n < 2) {
        return 0;
    }
    rounds = rijndaelKeySetupDec(rk, key, keyLength << 3);
    __memcpy(a, in, 8);
    memcpy(out, in + 1, length - 1);
    for (j = 5; j >= 0; j--) {
        for (i = n; i > 0; i--) {
            count = (unsigned long long)n * j + i;
            t = SWAP64(count);
            aeskw_xor64(a, (u8 *)&t, a);
            r = out[i - 1];
            rijndaelDecrypt(rk, rounds, a, a);
            out[i - 1] = r;
        }
    }
    if (memcmp(iv, a, 8) != 0) {
        ok = 0;
    }
    return ok;
}

/* 0x0222CD10 aeskw_xor64 */
void aeskw_xor64(const u8 *a, const u8 *b, u8 *dst)
{
    dst[0] = a[0] ^ b[0];
    dst[1] = a[1] ^ b[1];
    dst[2] = a[2] ^ b[2];
    dst[3] = a[3] ^ b[3];
    dst[4] = a[4] ^ b[4];
    dst[5] = a[5] ^ b[5];
    dst[6] = a[6] ^ b[6];
    dst[7] = a[7] ^ b[7];
}

/* Rijndael (AES), rijndael-alg-fst.c of the reference code */
#define Te0 atermset_Te0
#define Te1 atermset_Te1
#define Te2 atermset_Te2
#define Te3 atermset_Te3
#define Te4 atermset_Te4
#define Td0 atermset_Td0
#define Td1 atermset_Td1
#define Td2 atermset_Td2
#define Td3 atermset_Td3
#define Td4 atermset_Td4
#define rcon atermset_rcon

#define GETU32(pt) (((u32)(pt)[0] << 24) ^ ((u32)(pt)[1] << 16) ^ ((u32)(pt)[2] << 8) ^ ((u32)(pt)[3]))
#define PUTU32(ct, st)              \
    {                               \
        (ct)[0] = (u8)((st) >> 24); \
        (ct)[1] = (u8)((st) >> 16); \
        (ct)[2] = (u8)((st) >> 8);  \
        (ct)[3] = (u8)(st);         \
    }

/* 0x0222CA28 rijndaelKeySetupEnc: returns the number of rounds */
s32 rijndaelKeySetupEnc(u32 *rk, const u8 *key, s32 keyBits)
{
    s32 i = 0;
    u32 temp;

    rk[0] = GETU32(key);
    rk[1] = GETU32(key + 4);
    rk[2] = GETU32(key + 8);
    rk[3] = GETU32(key + 12);
    if (keyBits == 128) {
        for (;;) {
            temp = rk[3];
            rk[4] = rk[0] ^ (Te4[(temp >> 16) & 0xff] & 0xff000000) ^ (Te4[(temp >> 8) & 0xff] & 0x00ff0000) ^
                    (Te4[(temp) & 0xff] & 0x0000ff00) ^ (Te4[(temp >> 24)] & 0x000000ff) ^ rcon[i];
            rk[5] = rk[1] ^ rk[4];
            rk[6] = rk[2] ^ rk[5];
            rk[7] = rk[3] ^ rk[6];
            if (++i >= 10) {
                return 10;
            }
            rk += 4;
        }
    }
    rk[4] = GETU32(key + 16);
    rk[5] = GETU32(key + 20);
    if (keyBits == 192) {
        for (;;) {
            temp = rk[5];
            rk[6] = rk[0] ^ (Te4[(temp >> 16) & 0xff] & 0xff000000) ^ (Te4[(temp >> 8) & 0xff] & 0x00ff0000) ^
                    (Te4[(temp) & 0xff] & 0x0000ff00) ^ (Te4[(temp >> 24)] & 0x000000ff) ^ rcon[i];
            rk[7] = rk[1] ^ rk[6];
            rk[8] = rk[2] ^ rk[7];
            rk[9] = rk[3] ^ rk[8];
            if (++i >= 8) {
                return 12;
            }
            rk[10] = rk[4] ^ rk[9];
            rk[11] = rk[5] ^ rk[10];
            rk += 6;
        }
    }
    rk[6] = GETU32(key + 24);
    rk[7] = GETU32(key + 28);
    if (keyBits == 256) {
        for (;;) {
            temp = rk[7];
            rk[8] = rk[0] ^ (Te4[(temp >> 16) & 0xff] & 0xff000000) ^ (Te4[(temp >> 8) & 0xff] & 0x00ff0000) ^
                    (Te4[(temp) & 0xff] & 0x0000ff00) ^ (Te4[(temp >> 24)] & 0x000000ff) ^ rcon[i];
            rk[9] = rk[1] ^ rk[8];
            rk[10] = rk[2] ^ rk[9];
            rk[11] = rk[3] ^ rk[10];
            if (++i >= 7) {
                return 14;
            }
            temp = rk[11];
            rk[12] = rk[4] ^ (Te4[(temp >> 24)] & 0xff000000) ^ (Te4[(temp >> 16) & 0xff] & 0x00ff0000) ^
                     (Te4[(temp >> 8) & 0xff] & 0x0000ff00) ^ (Te4[(temp) & 0xff] & 0x000000ff);
            rk[13] = rk[5] ^ rk[12];
            rk[14] = rk[6] ^ rk[13];
            rk[15] = rk[7] ^ rk[14];
            rk += 8;
        }
    }
    return i;
}

#define SBOX(b) (Te4[(b)] & 0xff)
#define INVERT(w)                                 \
    x = rk[w];                                    \
    rk[w] = Td3[SBOX(x & 0xff)] ^                 \
            (Td2[SBOX((x >> 8) & 0xff)] ^         \
             (Td0[SBOX(x >> 24)] ^ Td1[SBOX((x >> 16) & 0xff)]));

/* 0x0222C864 rijndaelKeySetupDec: returns the number of rounds */
s32 rijndaelKeySetupDec(u32 *rk, const u8 *key, s32 keyBits)
{
    s32 rounds;
    s32 i;
    s32 j;
    u32 temp;
    u32 x;
    u32 *lo;
    u32 *hi;
    s32 round;

    rounds = rijndaelKeySetupEnc(rk, key, keyBits);
    i = 0;
    j = rounds * 4;
    if (j > 0) {
        lo = rk;
        hi = rk + j;
        do {
            temp = lo[0];
            lo[0] = hi[0];
            hi[0] = temp;
            temp = rk[i + 1];
            rk[i + 1] = rk[j + 1];
            rk[j + 1] = temp;
            temp = rk[i + 2];
            rk[i + 2] = rk[j + 2];
            rk[j + 2] = temp;
            temp = rk[i + 3];
            rk[i + 3] = rk[j + 3];
            rk[j + 3] = temp;
            lo += 4;
            i += 4;
            hi -= 4;
            j -= 4;
        } while (i < j);
    }
    for (round = 1; round < rounds; round++) {
        rk += 4;
        INVERT(0)
        INVERT(1)
        INVERT(2)
        INVERT(3)
    }
    return rounds;
}

/* 0x0222C444 rijndaelEncrypt */
void rijndaelEncrypt(const u32 *rk, s32 rounds, const u8 *pt, u8 *ct)
{
    u32 s0, s1, s2, s3, t0, t1, t2, t3;
    s32 r;

    s0 = GETU32(pt) ^ rk[0];
    s1 = GETU32(pt + 4) ^ rk[1];
    s2 = GETU32(pt + 8) ^ rk[2];
    s3 = GETU32(pt + 12) ^ rk[3];
    r = rounds >> 1;
    for (;;) {
        t0 = Te0[(s0 >> 24)] ^ Te1[(s1 >> 16) & 0xff] ^ Te2[(s2 >> 8) & 0xff] ^ Te3[(s3) & 0xff] ^ rk[4];
        t1 = Te0[(s1 >> 24)] ^ Te1[(s2 >> 16) & 0xff] ^ Te2[(s3 >> 8) & 0xff] ^ Te3[(s0) & 0xff] ^ rk[5];
        t2 = Te0[(s2 >> 24)] ^ Te1[(s3 >> 16) & 0xff] ^ Te2[(s0 >> 8) & 0xff] ^ Te3[(s1) & 0xff] ^ rk[6];
        t3 = Te0[(s3 >> 24)] ^ Te1[(s0 >> 16) & 0xff] ^ Te2[(s1 >> 8) & 0xff] ^ Te3[(s2) & 0xff] ^ rk[7];
        rk += 8;
        if (--r == 0) {
            break;
        }
        s0 = Te0[(t0 >> 24)] ^ Te1[(t1 >> 16) & 0xff] ^ Te2[(t2 >> 8) & 0xff] ^ Te3[(t3) & 0xff] ^ rk[0];
        s1 = Te0[(t1 >> 24)] ^ Te1[(t2 >> 16) & 0xff] ^ Te2[(t3 >> 8) & 0xff] ^ Te3[(t0) & 0xff] ^ rk[1];
        s2 = Te0[(t2 >> 24)] ^ Te1[(t3 >> 16) & 0xff] ^ Te2[(t0 >> 8) & 0xff] ^ Te3[(t1) & 0xff] ^ rk[2];
        s3 = Te0[(t3 >> 24)] ^ Te1[(t0 >> 16) & 0xff] ^ Te2[(t1 >> 8) & 0xff] ^ Te3[(t2) & 0xff] ^ rk[3];
    }
    s0 = (Te4[(t0 >> 24)] & 0xff000000) ^ (Te4[(t1 >> 16) & 0xff] & 0x00ff0000) ^ (Te4[(t2 >> 8) & 0xff] & 0x0000ff00) ^
         (Te4[(t3) & 0xff] & 0x000000ff) ^ rk[0];
    PUTU32(ct, s0);
    s1 = (Te4[(t1 >> 24)] & 0xff000000) ^ (Te4[(t2 >> 16) & 0xff] & 0x00ff0000) ^ (Te4[(t3 >> 8) & 0xff] & 0x0000ff00) ^
         (Te4[(t0) & 0xff] & 0x000000ff) ^ rk[1];
    PUTU32(ct + 4, s1);
    s2 = (Te4[(t2 >> 24)] & 0xff000000) ^ (Te4[(t3 >> 16) & 0xff] & 0x00ff0000) ^ (Te4[(t0 >> 8) & 0xff] & 0x0000ff00) ^
         (Te4[(t1) & 0xff] & 0x000000ff) ^ rk[2];
    PUTU32(ct + 8, s2);
    s3 = (Te4[(t3 >> 24)] & 0xff000000) ^ (Te4[(t0 >> 16) & 0xff] & 0x00ff0000) ^ (Te4[(t1 >> 8) & 0xff] & 0x0000ff00) ^
         (Te4[(t2) & 0xff] & 0x000000ff) ^ rk[3];
    PUTU32(ct + 12, s3);
}

/* 0x0222C01C rijndaelDecrypt */
void rijndaelDecrypt(const u32 *rk, s32 rounds, const u8 *ct, u8 *pt)
{
    u32 s0, s1, s2, s3, t0, t1, t2, t3;
    s32 r;

    s0 = GETU32(ct) ^ rk[0];
    s1 = GETU32(ct + 4) ^ rk[1];
    s2 = GETU32(ct + 8) ^ rk[2];
    s3 = GETU32(ct + 12) ^ rk[3];
    r = rounds >> 1;
    for (;;) {
        t0 = Td0[(s0 >> 24)] ^ Td1[(s3 >> 16) & 0xff] ^ Td2[(s2 >> 8) & 0xff] ^ Td3[(s1) & 0xff] ^ rk[4];
        t1 = Td0[(s1 >> 24)] ^ Td1[(s0 >> 16) & 0xff] ^ Td2[(s3 >> 8) & 0xff] ^ Td3[(s2) & 0xff] ^ rk[5];
        t2 = Td0[(s2 >> 24)] ^ Td1[(s1 >> 16) & 0xff] ^ Td2[(s0 >> 8) & 0xff] ^ Td3[(s3) & 0xff] ^ rk[6];
        t3 = Td0[(s3 >> 24)] ^ Td1[(s2 >> 16) & 0xff] ^ Td2[(s1 >> 8) & 0xff] ^ Td3[(s0) & 0xff] ^ rk[7];
        rk += 8;
        if (--r == 0) {
            break;
        }
        s0 = Td0[(t0 >> 24)] ^ Td1[(t3 >> 16) & 0xff] ^ Td2[(t2 >> 8) & 0xff] ^ Td3[(t1) & 0xff] ^ rk[0];
        s1 = Td0[(t1 >> 24)] ^ Td1[(t0 >> 16) & 0xff] ^ Td2[(t3 >> 8) & 0xff] ^ Td3[(t2) & 0xff] ^ rk[1];
        s2 = Td0[(t2 >> 24)] ^ Td1[(t1 >> 16) & 0xff] ^ Td2[(t0 >> 8) & 0xff] ^ Td3[(t3) & 0xff] ^ rk[2];
        s3 = Td0[(t3 >> 24)] ^ Td1[(t2 >> 16) & 0xff] ^ Td2[(t1 >> 8) & 0xff] ^ Td3[(t0) & 0xff] ^ rk[3];
    }
    s0 = (Td4[(t0 >> 24)] & 0xff000000) ^ (Td4[(t3 >> 16) & 0xff] & 0x00ff0000) ^ (Td4[(t2 >> 8) & 0xff] & 0x0000ff00) ^
         (Td4[(t1) & 0xff] & 0x000000ff) ^ rk[0];
    PUTU32(pt, s0);
    s1 = (Td4[(t1 >> 24)] & 0xff000000) ^ (Td4[(t0 >> 16) & 0xff] & 0x00ff0000) ^ (Td4[(t3 >> 8) & 0xff] & 0x0000ff00) ^
         (Td4[(t2) & 0xff] & 0x000000ff) ^ rk[1];
    PUTU32(pt + 4, s1);
    s2 = (Td4[(t2 >> 24)] & 0xff000000) ^ (Td4[(t1 >> 16) & 0xff] & 0x00ff0000) ^ (Td4[(t0 >> 8) & 0xff] & 0x0000ff00) ^
         (Td4[(t3) & 0xff] & 0x000000ff) ^ rk[2];
    PUTU32(pt + 8, s2);
    s3 = (Td4[(t3 >> 24)] & 0xff000000) ^ (Td4[(t2 >> 16) & 0xff] & 0x00ff0000) ^ (Td4[(t1 >> 8) & 0xff] & 0x0000ff00) ^
         (Td4[(t0) & 0xff] & 0x000000ff) ^ rk[3];
    PUTU32(pt + 12, s3);
}

/* MD5, md5c.c of RFC 1321 */

/* 0x0222BFF0 MY_MD5Init */
void MY_MD5Init(Md5 *md5)
{
    md5->count[0] = md5->count[1] = 0;
    md5->state[0] = 0x67452301;
    md5->state[1] = 0xefcdab89;
    md5->state[2] = 0x98badcfe;
    md5->state[3] = 0x10325476;
}

/* 0x0222BF70 MY_MD5Update */
void MY_MD5Update(Md5 *md5, const u8 *input, u32 length)
{
    u32 index;
    u32 partLength;
    u32 i;

    index = (md5->count[0] >> 3) & 0x3f;
    md5->count[0] += length << 3;
    if (md5->count[0] < (length << 3)) {
        md5->count[1]++;
    }
    md5->count[1] += length >> 29;
    partLength = 64 - index;
    if (length >= partLength) {
        atermset_MD5_memcpy(md5->buffer + index, input, partLength);
        atermset_MD5Transform(md5->state, md5->buffer);
        for (i = partLength; i + 63 < length; i += 64) {
            atermset_MD5Transform(md5->state, input + i);
        }
        index = 0;
    } else {
        i = 0;
    }
    atermset_MD5_memcpy(md5->buffer + index, input + i, length - i);
}

/* 0x0222BF14 MY_MD5Final */
void MY_MD5Final(u8 *digest, Md5 *md5)
{
    u8 bits[8];
    u32 index;
    u32 padLength;

    atermset_Encode(bits, md5->count, 8);
    index = (md5->count[0] >> 3) & 0x3f;
    if (index < 56) {
        padLength = 56 - index;
    } else {
        padLength = 120 - index;
    }
    MY_MD5Update(md5, atermset_PADDING, padLength);
    MY_MD5Update(md5, bits, 8);
    atermset_Encode(digest, md5->state, 16);
    atermset_MD5_memset((s8 *)md5, 0, sizeof(*md5));
}

#define S11 7
#define S12 12
#define S13 17
#define S14 22
#define S21 5
#define S22 9
#define S23 14
#define S24 20
#define S31 4
#define S32 11
#define S33 16
#define S34 23
#define S41 6
#define S42 10
#define S43 15
#define S44 21

#define F(x, y, z) (((x) & (y)) | ((~x) & (z)))
#define G(x, y, z) (((x) & (z)) | ((y) & (~z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | (~z)))
#define ROTATE_LEFT(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

#define FF(a, b, c, d, x, s, ac)                     \
    {                                                \
        (a) += F((b), (c), (d)) + (x) + (u32)(ac);   \
        (a) = ROTATE_LEFT((a), (s));                 \
        (a) += (b);                                  \
    }
#define GG(a, b, c, d, x, s, ac)                     \
    {                                                \
        (a) += G((b), (c), (d)) + (x) + (u32)(ac);   \
        (a) = ROTATE_LEFT((a), (s));                 \
        (a) += (b);                                  \
    }
#define HH(a, b, c, d, x, s, ac)                     \
    {                                                \
        (a) += H((b), (c), (d)) + (x) + (u32)(ac);   \
        (a) = ROTATE_LEFT((a), (s));                 \
        (a) += (b);                                  \
    }
#define II(a, b, c, d, x, s, ac)                     \
    {                                                \
        (a) += I((b), (c), (d)) + (x) + (u32)(ac);   \
        (a) = ROTATE_LEFT((a), (s));                 \
        (a) += (b);                                  \
    }

/* 0x0222B6B8 MD5Transform */
void atermset_MD5Transform(u32 *state, const u8 *block)
{
    u32 a = state[0], b = state[1], c = state[2], d = state[3], x[16];

    atermset_Decode(x, block, 64);

    /* Round 1 */
    FF(a, b, c, d, x[0], S11, 0xd76aa478);
    FF(d, a, b, c, x[1], S12, 0xe8c7b756);
    FF(c, d, a, b, x[2], S13, 0x242070db);
    FF(b, c, d, a, x[3], S14, 0xc1bdceee);
    FF(a, b, c, d, x[4], S11, 0xf57c0faf);
    FF(d, a, b, c, x[5], S12, 0x4787c62a);
    FF(c, d, a, b, x[6], S13, 0xa8304613);
    FF(b, c, d, a, x[7], S14, 0xfd469501);
    FF(a, b, c, d, x[8], S11, 0x698098d8);
    FF(d, a, b, c, x[9], S12, 0x8b44f7af);
    FF(c, d, a, b, x[10], S13, 0xffff5bb1);
    FF(b, c, d, a, x[11], S14, 0x895cd7be);
    FF(a, b, c, d, x[12], S11, 0x6b901122);
    FF(d, a, b, c, x[13], S12, 0xfd987193);
    FF(c, d, a, b, x[14], S13, 0xa679438e);
    FF(b, c, d, a, x[15], S14, 0x49b40821);

    /* Round 2 */
    GG(a, b, c, d, x[1], S21, 0xf61e2562);
    GG(d, a, b, c, x[6], S22, 0xc040b340);
    GG(c, d, a, b, x[11], S23, 0x265e5a51);
    GG(b, c, d, a, x[0], S24, 0xe9b6c7aa);
    GG(a, b, c, d, x[5], S21, 0xd62f105d);
    GG(d, a, b, c, x[10], S22, 0x2441453);
    GG(c, d, a, b, x[15], S23, 0xd8a1e681);
    GG(b, c, d, a, x[4], S24, 0xe7d3fbc8);
    GG(a, b, c, d, x[9], S21, 0x21e1cde6);
    GG(d, a, b, c, x[14], S22, 0xc33707d6);
    GG(c, d, a, b, x[3], S23, 0xf4d50d87);
    GG(b, c, d, a, x[8], S24, 0x455a14ed);
    GG(a, b, c, d, x[13], S21, 0xa9e3e905);
    GG(d, a, b, c, x[2], S22, 0xfcefa3f8);
    GG(c, d, a, b, x[7], S23, 0x676f02d9);
    GG(b, c, d, a, x[12], S24, 0x8d2a4c8a);

    /* Round 3 */
    HH(a, b, c, d, x[5], S31, 0xfffa3942);
    HH(d, a, b, c, x[8], S32, 0x8771f681);
    HH(c, d, a, b, x[11], S33, 0x6d9d6122);
    HH(b, c, d, a, x[14], S34, 0xfde5380c);
    HH(a, b, c, d, x[1], S31, 0xa4beea44);
    HH(d, a, b, c, x[4], S32, 0x4bdecfa9);
    HH(c, d, a, b, x[7], S33, 0xf6bb4b60);
    HH(b, c, d, a, x[10], S34, 0xbebfbc70);
    HH(a, b, c, d, x[13], S31, 0x289b7ec6);
    HH(d, a, b, c, x[0], S32, 0xeaa127fa);
    HH(c, d, a, b, x[3], S33, 0xd4ef3085);
    HH(b, c, d, a, x[6], S34, 0x4881d05);
    HH(a, b, c, d, x[9], S31, 0xd9d4d039);
    HH(d, a, b, c, x[12], S32, 0xe6db99e5);
    HH(c, d, a, b, x[15], S33, 0x1fa27cf8);
    HH(b, c, d, a, x[2], S34, 0xc4ac5665);

    /* Round 4 */
    II(a, b, c, d, x[0], S41, 0xf4292244);
    II(d, a, b, c, x[7], S42, 0x432aff97);
    II(c, d, a, b, x[14], S43, 0xab9423a7);
    II(b, c, d, a, x[5], S44, 0xfc93a039);
    II(a, b, c, d, x[12], S41, 0x655b59c3);
    II(d, a, b, c, x[3], S42, 0x8f0ccc92);
    II(c, d, a, b, x[10], S43, 0xffeff47d);
    II(b, c, d, a, x[1], S44, 0x85845dd1);
    II(a, b, c, d, x[8], S41, 0x6fa87e4f);
    II(d, a, b, c, x[15], S42, 0xfe2ce6e0);
    II(c, d, a, b, x[6], S43, 0xa3014314);
    II(b, c, d, a, x[13], S44, 0x4e0811a1);
    II(a, b, c, d, x[4], S41, 0xf7537e82);
    II(d, a, b, c, x[11], S42, 0xbd3af235);
    II(c, d, a, b, x[2], S43, 0x2ad7d2bb);
    II(b, c, d, a, x[9], S44, 0xeb86d391);

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    atermset_MD5_memset((s8 *)x, 0, sizeof(x));
}

/* 0x0222B688 Encode */
void atermset_Encode(u8 *dst, const u32 *src, u32 length)
{
    u32 i;

    for (i = 0; i < length; i += 4) {
        dst[i] = *src;
        dst[i + 1] = *src >> 8;
        dst[i + 2] = *src >> 16;
        dst[i + 3] = *src >> 24;
        src++;
    }
}

/* 0x0222B658 Decode */
void atermset_Decode(u32 *dst, const u8 *src, u32 length)
{
    u32 i;

    for (i = 0; i < length; i += 4) {
        *dst++ = (src[i + 3] << 24) | ((src[i + 2] << 16) | (src[i] | (src[i + 1] << 8)));
    }
}

/* 0x0222B63C MD5_memcpy */
void atermset_MD5_memcpy(u8 *dst, const u8 *src, u32 length)
{
    u32 i;

    for (i = 0; i < length; i++) {
        dst[i] = src[i];
    }
}

/* 0x0222B624 MD5_memset */
void atermset_MD5_memset(s8 *dst, s32 value, u32 length)
{
    u32 i;

    for (i = 0; i < length; i++) {
        *dst++ = (s8)value;
    }
}

/* 0x0222B5F8 MD5Encode: the digest of a block */
void MD5Encode(u8 *digest, const void *data, u32 length)
{
    Md5 md5;

    MY_MD5Init(&md5);
    MY_MD5Update(&md5, data, length);
    MY_MD5Final(digest, &md5);
}

/* 0x0222B5D4 GetTickCount: in milliseconds */
u32 atermset_GetTickCount(void)
{
    return (OS_GetTick() << 6) / 33514;
}

/* 0x0222B5A8 Calloc */
void *Calloc(u32 count, u32 size)
{
    u32 total = count * size;
    void *p = gAtermAlloc(total);

    if (p != NULL) {
        memset(p, 0, total);
    }
    return p;
}

/* 0x0222B594 Free */
void atermset_Free(void *p)
{
    gAtermFree(p);
}

/* 0x0222B558 PutHex: writes two hex digits, returns how many */
s32 PutHex(u8 *dst, s8 value)
{
    u8 byte;
    u8 *p;
    s32 i;
    s32 digit;
    s32 next;

    byte = value;
    p = dst;
    digit = (byte & 0xf0) >> 4;
    i = 0;
    next = byte & 0xf;
    do {
        if (digit <= 9) {
            *p++ = digit + '0';
        } else {
            *p++ = digit + ('A' - 10);
        }
        digit = next;
        i++;
    } while (i < 2);
    *p = 0;
    return p - dst;
}

/* 0x0222B51C PutMac: writes a station address with colons, returns the length */
s32 PutMac(u8 *dst, const s8 *mac)
{
    u8 *p = dst;
    s32 i;

    for (i = 0; i < 6; i++) {
        p += PutHex(p, *mac++);
        if (i < 5) {
            *p++ = ':';
        }
    }
    *p = 0;
    return p - dst;
}

/* 0x0222B3E8 ATERMi_ApConfigStart */
s32 ATERMi_ApConfigStart(s32 priority, s32 apCount, void (*callback)(const Status *status), void *(*alloc)(u32 size), void (*free)(void *p),
                       u32 stackSize)
{
    s32 result;

    if (gAtermApState >= STATE_SCANNING && gAtermApState <= STATE_KEY) {
        return RESULT_BUSY;
    }
    gMaxBssIdList = apCount;
    gAtermApState = STATE_FAILED;
    gAtermNotify = callback;
    gAtermAlloc = alloc;
    gAtermFree = free;
    gThreadStackSize = stackSize;
    result = InitAtermApcNetwork(apCount);
    bInitAtermApNetwork = 1;
    if (result < 0) {
        gAtermApResult = result;
        return result;
    }
    gThreadStack = gAtermAlloc(gThreadStackSize);
    if (gThreadStack == NULL) {
        gAtermApResult = RESULT_NO_MEMORY;
        return RESULT_NO_MEMORY;
    }
    if (OS_IsThreadAvailable() != 1) {
        gAtermApResult = RESULT_NO_THREADS;
        return RESULT_NO_THREADS;
    }
    OS_CreateThread(&gAtermThread, AutoConfigThread, NULL, gThreadStack + (gThreadStackSize & ~7), gThreadStackSize, priority);
    gAtermApState = STATE_SCANNING;
    gAtermApTimeout = atermset_GetTickCount() + 60000;
    bAtermApCanceled = 0;
    __clear(&gAtermApConfigParam, sizeof(gAtermApConfigParam));
    SendNotify();
    OS_WakeupThreadDirect(&gAtermThread);
    gAtermThreadId = 1;
    return RESULT_OK;
}

/* 0x0222B330 ATERMi_ApConfigEnd */
s32 ATERMi_ApConfigEnd(void)
{
    if (gAtermThreadId != 0) {
        s32 state = gAtermApState;

        bAtermApCanceled = 1;
        while (gAtermApState >= STATE_SCANNING && gAtermApState <= STATE_KEY) {
            OS_Sleep(100);
        }
        OS_Sleep(500);
        if (OS_IsThreadTerminated(&gAtermThread) == 0) {
            do {
                OS_WakeupThreadDirect(&gAtermThread);
                OS_JoinThread(&gAtermThread);
            } while (OS_IsThreadTerminated(&gAtermThread) == 0);
        }
        if (gThreadStack != NULL) {
            gAtermFree(gThreadStack);
            gThreadStack = NULL;
        }
        gAtermThreadId = 0;
        if (state != gAtermApState) {
            SendNotify();
        }
    }
    if (bInitAtermApNetwork > 0) {
        s32 result = FreeAtermApcNetwork();

        bInitAtermApNetwork = 0;
        return result;
    }
    return RESULT_BUSY;
}

/* 0x0222B2F0 ATERMi_ApConfigGetState */
s32 ATERMi_ApConfigGetState(Status *status)
{
    status->state = gAtermApState;
    if (gAtermApTimeout == NO_DEADLINE) {
        status->timeout = -1;
    } else {
        status->timeout = gAtermApTimeout - atermset_GetTickCount();
    }
    status->result = gAtermApResult;
    return 1;
}

/* 0x0222B2D8 ATERMi_ApConfigGetResult */
s32 ATERMi_ApConfigGetResult(NetResult *result)
{
    memcpy(result, &gAtermApConfigParam, sizeof(gAtermApConfigParam));
    return 1;
}

/* 0x0222B2BC SendNotify: tells the caller the state */
void SendNotify(void)
{
    Status status;

    ATERMi_ApConfigGetState(&status);
    gAtermNotify(&status);
}
