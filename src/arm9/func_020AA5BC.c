#include "types.h"

/* GameSpy qr2.c, send_heartbeat; struct qr2_buffer_s with MAX_DATA_SIZE 0x800 */
#define MAX_DATA_SIZE 0x800
#define AVAILABLE_BUFFER_LEN(a) (MAX_DATA_SIZE - (a)->len)

typedef struct {
    char buffer[MAX_DATA_SIZE];
    s32 len;
} QR2Buffer;

typedef struct {
    u32 s_addr;
} InAddr;

extern s32 data_021F5A20;          /* num_local_ips */
extern InAddr data_021F5A24[5];    /* local_ip_list */
extern u8 g_arm9_0212AB70[];
extern u8 g_arm9_0212AB7C[];
extern u8 g_arm9_0212AB88[];
extern u8 g_arm9_0212AB90[];
extern u8 g_arm9_0212AB94[];
extern u8 g_arm9_0212AB98[];
extern u8 g_arm9_0212ABA8[];
extern u8 g_arm9_0212ABB4[];
extern u8 g_arm9_0212ABC0[];

void sub_020ab44c(QR2Buffer *, s32, void *);
void sub_0201c50c(void *, void *, s32);
void sub_020ab840(QR2Buffer *, void *);
u8 *sub_0208d9bc(InAddr);
void sub_020ab8a0(QR2Buffer *, s32);
void sub_020ab034(u8 *, QR2Buffer *, s32, s32, s32, s32, s32, s32);
s32 sub_020b1590(s32, void *, s32, s32, void *, s32);
s32 sub_020b1c18(void);

void func_arm9_020AA5BC(u8 *qrec, s32 statechanged)
{
    QR2Buffer buf;
    s32 i;
    char ipkey[20];

    buf.len = 0;
    sub_020ab44c(&buf, 3, qrec + 0x84);
    for (i = 0; i < data_021F5A20; i++) {
        sub_0201c50c(ipkey, g_arm9_0212AB70, i);
        sub_020ab840(&buf, ipkey);
        sub_020ab840(&buf, sub_0208d9bc(data_021F5A24[i]));
    }
    sub_020ab840(&buf, g_arm9_0212AB7C);
    sub_020ab8a0(&buf, *(s32 *)(qrec + 0xc0));
    sub_020ab840(&buf, g_arm9_0212AB88);
    sub_020ab840(&buf, *(s32 *)(qrec + 0xc8) != 0 ? g_arm9_0212AB90 : g_arm9_0212AB94);
    if (statechanged != 0) {
        sub_020ab840(&buf, g_arm9_0212AB98);
        sub_020ab8a0(&buf, statechanged);
    }
    sub_020ab840(&buf, g_arm9_0212ABA8);
    sub_020ab840(&buf, qrec + 4);
    if (*(s32 *)(qrec + 0xa8) != 0) {
        sub_020ab840(&buf, g_arm9_0212ABB4);
        sub_020ab8a0(&buf, *(s32 *)(qrec + 0x104));
        sub_020ab840(&buf, g_arm9_0212ABC0);
        sub_020ab8a0(&buf, *(u16 *)(qrec + 0x108));
    }
    if (statechanged != 2) {
        sub_020ab034(qrec, &buf, 0xff, 0, 0xff, 0, 0xff, 0);
    } else {
        if (AVAILABLE_BUFFER_LEN(&buf) >= 1) {
            buf.buffer[buf.len++] = 0;
        }
    }
    sub_020b1590(*(s32 *)qrec, buf.buffer, buf.len, 0, qrec + 0xcc, 8);
    *(s32 *)(qrec + 0xac) = sub_020b1c18();
    *(s32 *)(qrec + 0xb0) = *(s32 *)(qrec + 0xac);
    if (statechanged != 0) {
        *(s32 *)(qrec + 0xb4) = 0;
    }
}
