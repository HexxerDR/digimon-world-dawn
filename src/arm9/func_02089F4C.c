#include "types.h"

/* inq_arpcache (NitroWiFi CPS, cps_arp.c) */

typedef struct {
    u32 ip;
    u8 mac[6];
    u16 tick;
} CpsArpEntry;

u32 func_02006B84(void);
void func_02006B98(u32 a);
unsigned long long func_02006490(void);
s32 func_0208A57C(u32 addr);
s32 func_0208A568(u32 addr);

extern u32 data_021F34A0;
extern u8 data_021F34B0[];
extern u8 data_021291A0[];
extern CpsArpEntry data_021F3514[];
extern u8 data_021F351E[];

u8 *func_arm9_02089F4C(u32 ip)
{
    u32 i;
    u8 *mac;
    u32 enabled;

    enabled = func_02006B84();
    mac = NULL;
    if (ip == 0x7f000001 || ip == data_021F34A0) {
        mac = data_021F34B0;
    } else if (func_0208A57C(ip) || func_0208A568(ip)) {
        mac = data_021291A0;
    } else {
        for (i = 0; i < 8; i++) {
            if (data_021F3514[i].ip == ip) {
                u32 offset;
                ip = (u32)(func_02006490() >> 16);
                offset = i * sizeof(CpsArpEntry);
                *(u16 *)((u8 *)data_021F351E + offset) = ip;
                mac = (u8 *)data_021F3514 + offset + 4;
                break;
            }
        }
    }
    func_02006B98(enabled);
    return mac;
}
