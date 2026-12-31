#include "types.h"

/* NitroWiFi CPS: dispatch_ip (network.c) */
extern u32 data_021F34A0; /* CPSMyIp */
extern void (*data_021F3490)(void *); /* CPSiFree */

static inline u16 CPS_htons(u16 data)
{
    return (u16)((data >> 8) | (data << 8));
}

#define CPS_GETUSHORT2(p) (CPS_htons(*(u16 *)(p)))
#define CPS_GETULONG2(p) (((u32)CPS_GETUSHORT2(p) << 16) | CPS_GETUSHORT2((p) + 2))

s32 sub_0208a4e0(u32);
u16 sub_0208a698(u8 *, u32);
void sub_02089c40(u8 *, u32, s32);
u8 *sub_02087ac0(u8 *, s32 *);
void sub_02087dd0(u8 *, u8 *, u32);
void sub_02088df4(u8 *, u8 *, u32);
void sub_02087fec(u8 *, u8 *, u32);

void func_arm9_020878C4(u8 *buf, u32 len)
{
    s32 fragmented;
    u32 header_len;
    u8 *data;
    u8 type;

    if (CPS_GETULONG2(&buf[0x10]) != CPS_GETULONG2(&buf[0xc])) {
        if (!sub_0208a4e0(CPS_GETULONG2(&buf[0x10])) || len < CPS_GETUSHORT2(&buf[2]) ||
            sub_0208a698(buf, (buf[0] & 0xf) * 4) != 0xFFFF) {
            return;
        }
        if (data_021F34A0 == CPS_GETULONG2(&buf[0x10])) {
            sub_02089c40(buf - 8, CPS_GETULONG2(&buf[0xc]), 1);
        }
    }
    buf = sub_02087ac0(buf, &fragmented);
    if (buf == NULL) {
        return;
    }
    header_len = (buf[0] & 0xf) * 4;
    data = buf + header_len;
    len = CPS_GETUSHORT2(&buf[2]) - header_len;
    type = buf[9];
    if (type == 0x11) {
        sub_02087dd0(buf, data, len);
    } else if (data_021F34A0 != 0) {
        if (type == 1) {
            sub_02088df4(buf, data, len);
        } else if (type == 6) {
            sub_02087fec(buf, data, len);
        }
    }
    if (fragmented) {
        data_021F3490(buf - 0xe);
    }
}
