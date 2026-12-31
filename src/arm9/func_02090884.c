#include "types.h"

void func_020075BC(u8 *src, u8 *dst, s32 n);
s32 func_0201A1C0(void *a, void *b, s32 n);
void func_02091708(void *ctx);

// Layout from the ROM listing: resumed 0x30, reuse 0x31, cipher suite 0x32, server random 0x54, session id 0x74,
// state 0x455
struct SslConn {
    u8 pad0[0x30];
    u8 resumed;
    u8 reuse;
    u16 cipherSuite;
    u8 pad1[0x20];
    u8 serverRandom[0x20];
    u8 sessionId[0x20];
    u8 pad2[0x3c1];
    u8 state;
};

// Template: rcv_server_hello (pokebw2 ssl.c:749); the ROM never takes the error branch, so it is dropped
void func_arm9_02090884(struct SslConn *ctx, u8 *msg)
{
    s32 sidLen;
    u8 cached;

    msg += 2;
    func_020075BC(msg, ctx->serverRandom, 0x20);
    msg += 0x20;
    sidLen = *msg++;
    cached = ctx->resumed;
    if (cached && sidLen == 0x20 && func_0201A1C0(ctx->sessionId, msg, 0x20) == 0) {
        ctx->reuse = 1;
    } else {
        if (cached) {
            func_02091708(ctx);
        }
        if (sidLen == 0) {
            ctx->resumed = 0;
        } else {
            func_020075BC(msg, ctx->sessionId, 0x20);
            ctx->resumed = 1;
        }
        ctx->reuse = 0;
    }
    msg += sidLen;
    ctx->cipherSuite = (msg[0] << 8) + msg[1];
    ctx->state = 2;
}
