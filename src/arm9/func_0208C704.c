#include "types.h"

// SOCLi_WriteCallBack (NitroWiFi SOC socl_write.c; ntrtwl template, older version: no RESET flag / TcpClose)

typedef struct {
    u8 pad[0x100];
    u16 in;         // 0x100
    u16 out;        // 0x102
    u8 waiting[8];  // 0x104
} SOCLiSocketSendCommandPipe;

typedef struct {
    u8 pad00[0x48];
    u32 sndbuf_size;    // 0x48
    u8 *sndbuf_data;    // 0x4c
    u8 pad50[0x18];
    SOCLiSocketSendCommandPipe *send_pipe; // 0x68
    u8 pad6c[4];
    s16 state;          // 0x70
    u8 pad72;
    s8 flag_mode;       // 0x73
} SOCLSocket;

typedef struct {
    u8 pad00[4];
    SOCLSocket *socket; // 0x04
    u8 pad08[0x18];
    u16 wrtbuf_after;   // 0x20
    u8 pad22[2];
    u16 local_port;     // 0x24
    u16 remote_port;    // 0x26
    u32 remote_ip;      // 0x28
} SOCLiCommandWrite;

void func_0208768C(u16 a, u16 b, u32 c);
s32 func_0208C648(s32 a);
s32 func_0208C5A4(u8 *p, s32 n, SOCLiCommandWrite *ctx);
s32 func_02086B44(u8 *p, s32 n);
void func_02004DEC(void *a);

static inline BOOL SOCL_SocketIsTCP(SOCLSocket *socket)
{
    return (socket->flag_mode == 0 || socket->flag_mode == 4);
}

s32 func_arm9_0208C704(void *arg)
{
    SOCLiCommandWrite *cpacket = (SOCLiCommandWrite *)arg;
    SOCLSocket *socket = cpacket->socket;
    SOCLiSocketSendCommandPipe *send_pipe = socket->send_pipe;
    u8 *sndbuf;
    s32 sndbuf_len;
    s32 sndbuf_offset;
    s32 copied = 0;
    s32 result;

    if (!SOCL_SocketIsTCP(socket) || (socket->state & 4)) {
        if (cpacket->remote_ip) {
            func_0208768C(cpacket->local_port, cpacket->remote_port, cpacket->remote_ip);
        }
        sndbuf_offset = SOCL_SocketIsTCP(socket) ? 0x36 : 0x2a;
        sndbuf = socket->sndbuf_data + sndbuf_offset;
        if (SOCL_SocketIsTCP(socket)) {
            sndbuf_len = func_0208C648((s32)socket->sndbuf_size - sndbuf_offset);
        } else {
            sndbuf_len = (s32)socket->sndbuf_size - sndbuf_offset;
        }
        for (;;) {
            result = func_0208C5A4(sndbuf, sndbuf_len, cpacket);
            if (result <= 0) {
                break;
            }
            result = func_02086B44(sndbuf, result);
            if (result <= 0) {
                if (SOCL_SocketIsTCP(socket)) {
                    socket->state &= ~0xe;
                }
                copied = -76;
                break;
            }
            copied += result;
        }
    } else {
        copied = -76;
    }
    send_pipe->out = cpacket->wrtbuf_after;
    func_02004DEC(&send_pipe->waiting);
    return copied;
}
