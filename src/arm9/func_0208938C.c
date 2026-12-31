#include "types.h"

/* NitroWiFi CPS: send_tcp (network.c) */
typedef struct {
    u8 pad0[8];
    u8 state;
    u8 pad9;
    u16 local_port;
    u8 padc[0x18 - 0xc];
    u16 remote_port;
    u8 pad1a[2];
    u32 remote_ip;
    u8 pad20[4];
    u32 ackno;
    u32 seqno;
    u8 pad2c[0x3c - 0x2c];
    u32 rcvbuf_size;
    u8 pad40[4];
    u32 rcvbufp;
    u8 pad48[4];
    u8 *sndbuf_data;
} CPSSoc;

typedef struct {
    u8 pad0[4];
    void *current;
} OSThreadInfo;

extern OSThreadInfo data_021308FC;
extern u32 data_021F34A0; /* CPSMyIp */
extern u8 data_021F36FC[]; /* tcpip_thread */
extern u8 data_021F34D8[]; /* tmpbuf */
extern u16 data_021F344C; /* mymss */

u32 sub_0208a6dc(u8 *, u32, u32);
u16 sub_0208a6c0(u16);
void sub_02089810(u8 *, u32, u8 *, u32, u32, s32);

static inline u16 CPS_htons(u16 data)
{
    return (u16)((data >> 8) | (data << 8));
}

#define CPS_USHORT2_HOST(p) (*(u16 *)(p))
#define CPS_SETUSHORT2(p, v) CPS_USHORT2_HOST(p) = CPS_htons((u16)(v))
#define CPS_SETULONG2(p, v)                       \
    do {                                          \
        CPS_SETUSHORT2(p, (u32)(v) >> 16);        \
        CPS_SETUSHORT2((p) + 2, v);               \
    } while (0)

void func_arm9_0208938C(u8 *data, u32 len, CPSSoc *soc, u8 flag, u16 urg)
{
    u8 *hdr;
    u32 this_tcp_size;

    if (soc->state == 0) {
        return;
    }
    if (data_021308FC.current == data_021F36FC) {
        hdr = data_021F34D8 + 0x22;
    } else {
        hdr = soc->sndbuf_data + 0x22;
    }
    if (flag & 2) {
        this_tcp_size = 0x18;
    } else {
        this_tcp_size = 0x14;
    }
    CPS_SETULONG2(&hdr[-12], data_021F34A0);
    CPS_SETULONG2(&hdr[-8], soc->remote_ip);
    CPS_SETUSHORT2(&hdr[-4], 6);
    CPS_SETUSHORT2(&hdr[-2], this_tcp_size + len);
    CPS_SETUSHORT2(&hdr[0], soc->local_port);
    CPS_SETUSHORT2(&hdr[2], soc->remote_port);
    CPS_SETULONG2(&hdr[4], soc->seqno);
    CPS_SETULONG2(&hdr[8], soc->ackno);
    hdr[12] = (this_tcp_size / sizeof(u32)) << 4;
    hdr[13] = flag;
    CPS_SETUSHORT2(&hdr[14], soc->rcvbuf_size - soc->rcvbufp);
    CPS_SETUSHORT2(&hdr[16], 0);
    CPS_USHORT2_HOST(&hdr[18]) = 0;
    if (flag & 2) {
        CPS_SETULONG2(&hdr[20], data_021F344C + (2 << 24 | 4 << 16));
    }
    CPS_SETUSHORT2(&hdr[16], sub_0208a6c0(sub_0208a6dc(data, len, sub_0208a6dc(&hdr[-12], this_tcp_size + 12, 0))));
    sub_02089810(hdr, this_tcp_size, data, len, soc->remote_ip, 6);
    soc->seqno += len;
    if (flag & 3) {
        soc->seqno++;
    }
}
