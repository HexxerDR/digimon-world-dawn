#include "types.h"

/* GameSpy qr2.c, send_keepalive; struct qr2_buffer_s with MAX_DATA_SIZE 0x800 */
typedef struct {
    char buffer[0x800];
    s32 len;
} QR2Buffer;

void sub_020ab44c(QR2Buffer *, s32, void *);
s32 sub_020b1590(s32, void *, s32, s32, void *, s32);
s32 sub_020b1c18(void);

void func_arm9_020AA7D0(u8 *qrec)
{
    QR2Buffer buf;

    buf.len = 0;
    sub_020ab44c(&buf, 8, qrec + 0x84);
    sub_020b1590(*(s32 *)qrec, buf.buffer, buf.len, 0, qrec + 0xcc, 8);
    *(s32 *)(qrec + 0xb0) = sub_020b1c18();
}
