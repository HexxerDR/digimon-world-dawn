#include "types.h"

/* GameSpy qr2.c, enum_local_ips */
#define MAX_LOCAL_IP 5

typedef struct {
    u8 b[4];
} InAddr;

typedef struct {
    char *h_name;
    char **h_aliases;
    s16 h_addrtype;
    s16 h_length;
    u8 **h_addr_list;
} HostEnt;

extern s32 data_021F5A20;                   /* num_local_ips */
extern InAddr data_021F5A24[MAX_LOCAL_IP];  /* local_ip_list */

HostEnt *sub_020b182c(void);

void func_arm9_020AB7B4(void)
{
    HostEnt *phost;

    phost = sub_020b182c();
    if (phost == NULL) {
        return;
    }
    for (data_021F5A20 = 0; data_021F5A20 < MAX_LOCAL_IP; data_021F5A20++) {
        if (phost->h_addr_list[data_021F5A20] == 0) {
            break;
        }
        __memcpy(&data_021F5A24[data_021F5A20], phost->h_addr_list[data_021F5A20], sizeof(InAddr));
    }
}
