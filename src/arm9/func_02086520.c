#include "types.h"

/* NitroWiFi CPS: scavenger thread. Once a second: get / renew the address (DHCP or fixed), expire ARP
   entries and IP fragments, time out connection set-ups, SSL session expiry. */

typedef struct OSThread OSThread;

typedef struct CpsSocketBuffer {
    s32 size;
    u8 *data;
} CpsSocketBuffer;

typedef struct CpsSocket {
    OSThread *thread;    /* 0x00 */
    u32 waiting;         /* 0x04 */
    u8 state;            /* 0x08 */
    u8 sslEnabled;       /* 0x09 */
    u16 localPort;       /* 0x0A */
    void *ssl;           /* 0x0C */
    s32 tick;            /* 0x10 */
    u32 localIp;         /* 0x14 */
    u16 remotePort;      /* 0x18 */
    u16 boundRemotePort; /* 0x1A */
    u32 remoteIp;        /* 0x1C */
    u32 boundRemoteIp;   /* 0x20 */
    u8 unk24[0x3C - 0x24];
    CpsSocketBuffer recvBuf; /* 0x3C */
    s32 recvLength;          /* 0x44 */
    CpsSocketBuffer sendBuf; /* 0x48 */
    CpsSocketBuffer unk50;   /* 0x50 */
    CpsSocketBuffer writeBuf; /* 0x58 */
    u32 writeLength;         /* 0x60 */
} CpsSocket;

struct OSThread {
    u8 unk0[0x68];
    OSThread *next;         /* 0x68 */
    u8 unk6C[0xA4 - 0x6C];
    CpsSocket *specific[3]; /* 0xA4 */
};

typedef struct OSThreadInfo {
    u8 unk0[8];
    OSThread *list; /* 0x08 */
} OSThreadInfo;

typedef struct CpsArpEntry {
    u32 ip;
    u8 mac[6];
    u16 tick;
} CpsArpEntry;

typedef struct CpsFragment {
    u32 source;
    u16 count; /* 0x04 */
    u8 unk6[0x2C - 6];
    s32 tick;  /* 0x2C */
    u8 *data;
    u8 *buffer; /* 0x34 */
} CpsFragment;

enum { DHCP_START, DHCP_BOUND, DHCP_REBINDING, DHCP_NONE };
enum { CPS_STATUS_NO_LINK = 1, CPS_STATUS_DHCP, CPS_STATUS_LEASE_LOST };

extern s32 g_arm9_021F345C;                        /* CPSNoIpReason */
extern u32 g_arm9_021F3460;                        /* CPSMode: bit 0 = no DHCP */
extern u32 g_arm9_021F347C;                        /* CPSGatewayIp */
extern void (*g_arm9_021F348C)(void);              /* scavenger callback */
extern void (*g_arm9_021F3490)(void *p);           /* free */
extern u32 g_arm9_021F3494;                        /* calm down request */
extern s32 (*g_arm9_021F3498)(void);               /* link is on */
extern CpsSocket g_arm9_021F3574;                  /* DHCP socket */
extern u8 g_arm9_021F393C[0x180];                  /* its receive buffer */
extern u8 g_arm9_021F37BC[0x180];                  /* its send buffer */
extern CpsArpEntry g_arm9_021F3514[8];
extern CpsFragment g_arm9_021F3ABC[8];
extern OSThreadInfo g_arm9_021308FC;

void sub_02007528(void *p, s32 v, s32 n);  /* MI_CpuFill8 */
void sub_0208773c(CpsSocket *s);           /* CPS_SocRegister */
void sub_02087724(void);                   /* CPS_SocUnRegister */
void sub_02004b48(s32 ms);                 /* OS_Sleep */
unsigned long long sub_02006490(void);     /* OS_GetTick */
void sub_0208698c(void);                   /* set_fixed_ip */
s32 sub_02085d38(void);                    /* dhcp_discover_server */
s32 sub_02085c10(s32 *timer, s32 mode);    /* dhcp_request_server */
void sub_02085ba0(void);                   /* dhcp_release_server */
void sub_0208abac(s32 reason);             /* reset_network_vars */
void sub_02089e4c(u32 ip);                 /* send_arprequest */
void sub_02004db8(OSThread *t);            /* OS_WakeupThreadDirect */
void sub_0208e16c(s32 now);                /* CPSi_SslPeriodical */

void func_arm9_02086520(void)
{
    s32 dhcp, arp, first, timer;
    s32 now;
    s32 i;
    OSThread *thread;

    g_arm9_021F3494 = 0;
    sub_02007528(&g_arm9_021F3574, 0, sizeof(CpsSocket));
    g_arm9_021F3574.recvBuf.size = sizeof(g_arm9_021F393C);
    g_arm9_021F3574.recvBuf.data = g_arm9_021F393C;
    g_arm9_021F3574.sendBuf.size = sizeof(g_arm9_021F37BC);
    g_arm9_021F3574.sendBuf.data = g_arm9_021F37BC;
    sub_0208773c(&g_arm9_021F3574);
    arp = 1;
    first = 1;
    timer = 1;
    g_arm9_021F345C = CPS_STATUS_NO_LINK;
    dhcp = DHCP_START;
    for (;;) {
        sub_02004b48(1000);
        if (g_arm9_021F3494) {
            break;
        }
        now = sub_02006490() >> 16;
        if (g_arm9_021F3498()) {
            if (--timer == 0) {
                if (g_arm9_021F3460 & 1) {
                    if (!dhcp) {
                        sub_0208698c();
                        dhcp = DHCP_BOUND;
                    }
                } else {
                    switch (dhcp) {
                    case DHCP_START:
                        if (first) {
                            g_arm9_021F345C = CPS_STATUS_DHCP;
                            first = 0;
                        }
                        if (!sub_02085d38() || !sub_02085c10(&timer, 0)) {
                            sub_0208698c();
                            dhcp = DHCP_NONE;
                        } else {
                            dhcp = DHCP_BOUND;
                        }
                        break;
                    case DHCP_BOUND:
                        if (!sub_02085c10(&timer, 1)) {
                            if ((u32)timer < 60) {
                                dhcp = DHCP_REBINDING;
                            }
                        }
                        break;
                    case DHCP_REBINDING:
                        if (sub_02085c10(&timer, 2)) {
                            dhcp = DHCP_BOUND;
                        } else if ((u32)timer < 60) {
                            sub_0208abac(CPS_STATUS_LEASE_LOST);
                            dhcp = DHCP_START;
                            timer = 1;
                            arp = 1;
                        }
                        break;
                    case DHCP_NONE:
                        break;
                    }
                }
            }
        } else {
            sub_0208abac(CPS_STATUS_NO_LINK);
            dhcp = DHCP_START;
            timer = 1;
            arp = 1;
        }
        for (i = 0; i < 8; i++) {
            if (g_arm9_021F3514[i].ip && ((s16)(now - g_arm9_021F3514[i].tick) > 957)) {
                g_arm9_021F3514[i].ip = 0;
            }
        }
        if (g_arm9_021F347C && !--arp) {
            sub_02089e4c(g_arm9_021F347C);
            arp = 105;
        }
        for (thread = g_arm9_021308FC.list; thread; thread = thread->next) {
            CpsSocket *socket = thread->specific[0];
            if (socket && socket->thread) {
                if (socket->state == 3 && now - socket->tick > 39) {
                    socket->state = 1;
                    socket->remotePort = socket->boundRemotePort;
                    socket->remoteIp = socket->boundRemoteIp;
                } else if (socket->state == 2 && now - socket->tick > 39) {
                    if (socket->waiting == 1) {
                        socket->state = 0;
                        socket->waiting = 0;
                        sub_02004db8(socket->thread);
                    }
                } else if (socket->state != 4 && socket->waiting == 2) {
                    socket->waiting = 0;
                    sub_02004db8(socket->thread);
                }
            }
        }
        for (i = 0; i < 8; i++) {
            if (g_arm9_021F3ABC[i].count && now - g_arm9_021F3ABC[i].tick > 239) {
                g_arm9_021F3490(g_arm9_021F3ABC[i].buffer);
                g_arm9_021F3ABC[i].count = 0;
            }
        }
        sub_0208e16c(now);
        if (g_arm9_021F348C) {
            g_arm9_021F348C();
        }
    }
    if (!(g_arm9_021F3460 & 1) && dhcp != DHCP_NONE) {
        sub_02085ba0();
    }
    sub_02087724();
}
