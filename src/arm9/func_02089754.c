#include "types.h"

// send_ping (NitroWiFi CPS network.c): sends an ICMP echo request.
// The sequence counter is the function-static pingseq of the original (at 0x021F3450); as an extern symbol
// CW swaps lr/ip for the two counter loads (4 words), as a function static it matches.
extern u8 g_arm9_021308FC[];


u32 func_0208A6DC(void *data, u32 len, u32 sum);
s32 func_0208A6C0(u16 x);
void func_02089810(void *p, s32 n, void *d, u32 len, u32 x, s32 one);

typedef struct Soc {
    u8 pad0[0xa];
    u16 local_port;
    u8 padc[0x1c - 0xc];
    u32 remote_ip;
    u8 pad20[0x4c - 0x20];
    u8 *sndbuf;
} Soc;

void func_arm9_02089754(u8 *data, u32 len, Soc *soc)
{
    u8 *icmp = soc->sndbuf + 0x22;
    static u16 data_021F3450 = 0;
    s32 c;

    *(u16 *)&icmp[0] = 8;
    *(u16 *)&icmp[4] = (u16)*(u32 *)(g_arm9_021308FC + 4);
    *(u16 *)&icmp[2] = 0;
    soc->local_port = data_021F3450;
    *(u16 *)&icmp[6] = data_021F3450++;
    c = func_0208A6C0((u16)func_0208A6DC(data, len, func_0208A6DC(icmp, 8, 0)));
    *(u16 *)&icmp[2] = (u16)((c >> 8) | (c << 8));
    func_02089810(icmp, 8, data, len, soc->remote_ip, 1);
}
