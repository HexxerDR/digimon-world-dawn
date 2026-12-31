#include "types.h"

/* dhcp_setcommon (NitroWiFi CPS; hgss libCPS cps_dhcp.c) */
typedef unsigned long long u64;

typedef struct CpsRandom_02086380 {
    u64 random;     /* 0x021F34C0 */
    u64 randomMul;  /* 0x021F34C8 */
    u64 randomAdd;  /* 0x021F34D0 */
} CpsRandom_02086380;

extern CpsRandom_02086380 g_arm9_021F34C0;
extern u32 g_arm9_021F34A0;
extern u8 g_arm9_021F34B0[];
extern u8 data_021291A0[];

void func_02007528(void *p, u8 v, u32 n);
void func_020075BC(const void *src, void *dst, u32 len);

#define SWAP(x) ((u16)(((x) >> 8) | ((x) << 8)))

u8 *func_arm9_02086380(u8 *packet, int type, u32 *xid)
{
    u32 id;
    func_02007528(packet, 0, 236);
    *(u16 *)(packet + 0) = 0x101;
    packet[2] = 6;
    g_arm9_021F34C0.random = g_arm9_021F34C0.randomMul * g_arm9_021F34C0.random + g_arm9_021F34C0.randomAdd;
    id = g_arm9_021F34C0.random >> 32;
    if (xid) {
        *xid = id;
    }
    *(u16 *)(packet + 4) = SWAP((u16)(id >> 16));
    *(u16 *)(packet + 6) = SWAP((u16)id);
    *(u16 *)(packet + 12) = SWAP((u16)(g_arm9_021F34A0 >> 16));
    *(u16 *)(packet + 14) = SWAP((u16)g_arm9_021F34A0);
    func_020075BC(g_arm9_021F34B0, packet + 28, 6);
    *(u16 *)(packet + 236) = 0x8263;
    *(u16 *)(packet + 238) = 0x6353;
    *(u16 *)(packet + 240) = 0x135;
    packet[242] = type;
    packet[243] = 61;
    packet[244] = 7;
    packet[245] = 1;
    func_020075BC(g_arm9_021F34B0, packet + 246, 6);
    packet[252] = 12;
    packet[253] = 10;
    func_020075BC(data_021291A0 + 8, packet + 254, 10);
    packet[264] = 55;
    packet[265] = 3;
    packet[266] = 1;
    packet[267] = 3;
    packet[268] = 6;
    return packet + 269;
}