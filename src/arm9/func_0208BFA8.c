#include "types.h"

// SOCLi_ReadCallBack (NitroWiFi SOC socl_read.c; ntrtwl template, older version without the reset check)

typedef struct {
    u8 pad[0xf8];
    s32 consumed;       // 0xf8
    u16 consumed_min;   // 0xfc
} SOCLiSocketRecvCommandPipe;

typedef struct {
    u8 pad00[8];
    u8 cps_state;       // 0x08
    u8 pad09[0x64 - 9];
    SOCLiSocketRecvCommandPipe *recv_pipe; // 0x64
    u8 pad68[0x73 - 0x68];
    s8 flag_mode;       // 0x73
} SOCLSocket;

typedef struct {
    u8 pad00[4];
    SOCLSocket *socket; // 0x04
    u8 pad08[8];
    u8 *buffer;         // 0x10
    s32 buffer_len;     // 0x14
    u16 *remote_port;   // 0x18
    void *remote_ip;    // 0x1c
} SOCLiCommandRead;

u8 *func_0208714C(u32 *len);
void func_02004B48(s32 ms);
void func_020075BC(const void *src, void *dst, u32 n);
void func_02087040(u32 n);
s32 func_0208C1E4(SOCLSocket *socket, u8 *buf, s32 len, u16 *port, void *ip);
s32 func_0208BF00(SOCLSocket *socket);

static inline BOOL SOCL_SocketIsTCP(SOCLSocket *socket)
{
    return (socket->flag_mode == 0 || socket->flag_mode == 4);
}

s32 func_arm9_0208BFA8(void *arg)
{
    SOCLiCommandRead *cpacket = (SOCLiCommandRead *)arg;
    s32 buffer_len;
    SOCLSocket *socket;
    SOCLiSocketRecvCommandPipe *recv_pipe;
    u8 *buffer;
    u16 *remote_port;
    void *remote_ip;
    u8 *cpsbuffer;
    u32 cpsbuffer_len;
    s32 consumed;
    int result;

    socket = cpacket->socket;
    recv_pipe = socket->recv_pipe;
    buffer = cpacket->buffer;
    buffer_len = cpacket->buffer_len;
    remote_port = cpacket->remote_port;
    remote_ip = cpacket->remote_ip;
    consumed = recv_pipe->consumed;
    for (;;) {
        cpsbuffer = func_0208714C(&cpsbuffer_len);
        if (cpsbuffer == NULL || (s32)cpsbuffer_len - consumed > 0) {
            break;
        }
        if (SOCL_SocketIsTCP(socket) && socket->cps_state != 4) {
            cpsbuffer = NULL;
            break;
        }
        func_02004B48(10);
    }

    if (socket->flag_mode == 4) {
        if (cpsbuffer == NULL) {
            return 0;
        }
        if (buffer_len > cpsbuffer_len) {
            buffer_len = cpsbuffer_len;
        }
        func_020075BC(cpsbuffer, buffer, buffer_len);
        func_02087040(buffer_len);
        return buffer_len;
    }

    if (cpsbuffer) {
        result = func_0208C1E4(socket, buffer, buffer_len, remote_port, remote_ip);
    } else {
        result = 0;
    }
    if (result <= 0) {
        return result;
    }
    if (recv_pipe->consumed >= (s32)recv_pipe->consumed_min) {
        (void)func_0208BF00(socket);
    }
    return result;
}
