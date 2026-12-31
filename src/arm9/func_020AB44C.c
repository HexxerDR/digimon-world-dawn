#include "types.h"

/* template: qr_add_packet_header (qr2.c), relative shape 0.79 */
void func_arm9_020AB44C(u8 *buf, u8 ptype, u8 *reqkey)
{
    buf[0] = ptype;
    __memcpy(buf + 1, reqkey, 4);
    *(s32 *)(buf + 0x800) = 5;
}
