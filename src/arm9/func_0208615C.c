#include "types.h"

/* dhcp_send_request (hgss libCPS cps_dhcp.c) */
extern u32 g_arm9_021F3484;
extern u32 g_arm9_021F3470;
extern u8 g_arm9_021F37BC[];

u8 *func_02086380(u8 *p, s32 a, u32 *out);
u8 *func_02086340(s32 a, s32 b, u8 *c, s32 d);
void func_02086B44(void *p, s32 n);

s32 func_arm9_0208615C(s32 renew)
{
    s32 xid;
    u8 *packet = g_arm9_021F37BC + 0x2A;
    u8 *p = func_02086380(packet, 3, (u32 *)&xid);
    if (!renew) {
        p[0] = 50;
        p[1] = 4;
        p[2] = (s32)(u16)(g_arm9_021F3484 >> 16) >> 8;
        p[3] = g_arm9_021F3484 >> 16;
        p[4] = (s32)(u16)g_arm9_021F3484 >> 8;
        p[5] = g_arm9_021F3484;
        p[6] = 54;
        p[7] = 4;
        p[8] = (s32)(u16)(g_arm9_021F3470 >> 16) >> 8;
        p[9] = g_arm9_021F3470 >> 16;
        p[10] = (s32)(u16)g_arm9_021F3470 >> 8;
        p[11] = g_arm9_021F3470;
        p += 12;
    }
    *p++ = 255;
    p = func_02086340(0, 300, p, p - packet);
    func_02086B44(packet, p - packet);
    return xid;
}
