#include "types.h"

// Only the fields this function touches, at the ROM's offsets.
typedef struct SslCtx20900CC {
    u8 masterSecret[0x32];   // 0x00
    u16 cipherSuite;         // 0x32
    u8 clientRandom[0x20];   // 0x34
    u8 serverRandom[0x20];   // 0x54
    u8 keyBlock[0x48];       // 0x74
    u8 *sendMacSecret;       // 0xbc
    u8 *sendKey;             // 0xc0
    u8 pad_c4[0xc8 - 0xc4];
    u8 sendRc4[0x18];        // 0xc8
    u8 pad_e0[0x1d4 - 0xe0];
    u8 *recvMacSecret;       // 0x1d4
    u8 *recvKey;             // 0x1d8
    u8 pad_1dc[0x1e0 - 0x1dc];
    u8 recvRc4[0x18];        // 0x1e0
    u8 pad_1f8[0x348 - 0x1f8];
    u8 sha1Snapshot[0x3fc - 0x348];  // 0x348
    u8 md5Snapshot[0x454 - 0x3fc];   // 0x3fc
    u8 isServer;                     // 0x454
} SslCtx20900CC;

void func_0209213C(void *hash);
void func_0209207C(void *hash, u8 *data, s32 len);
void func_02092008(void *hash, u8 *digest);
void func_02091AFC(void *hash);
void func_02091A3C(void *hash, u8 *data, s32 len);
void func_020919C8(void *hash, u8 *out);
void func_020929AC(void *rc4, u8 *key, s32 len);

// CPSSL create_key_block (pokebw2 / hgss libCPS template)
void func_arm9_020900CC(SslCtx20900CC *ctx)
{
    int round;
    int i;
    u8 seed;
    u8 digest[20];
    void *hash;
    int macLen;
    int keyLen;
    int ivLen;
    int total;

    switch (ctx->cipherSuite) {
    case 4:
        macLen = 16;
        keyLen = 16;
        ivLen = 0;
        break;
    case 5:
        macLen = 20;
        keyLen = 16;
        ivLen = 0;
        break;
    }
    total = (macLen + keyLen + ivLen) * 2;
    for (round = 0; round * 16 < total; round++) {
        hash = ctx->sha1Snapshot;
        func_0209213C(hash);
        seed = 'A' + round;
        for (i = 0; i < round + 1; i++) {
            func_0209207C(hash, &seed, 1);
        }
        func_0209207C(hash, ctx->masterSecret, 48);
        func_0209207C(hash, ctx->serverRandom, 32);
        func_0209207C(hash, ctx->clientRandom, 32);
        func_02092008(hash, digest);
        hash = ctx->md5Snapshot;
        func_02091AFC(hash);
        func_02091A3C(hash, ctx->masterSecret, 48);
        func_02091A3C(hash, digest, 20);
        func_020919C8(hash, ctx->keyBlock + round * 16);
    }
    if (ctx->isServer) {
        ctx->recvMacSecret = ctx->keyBlock;
        ctx->recvKey = ctx->recvMacSecret + macLen * 2;
        ctx->sendMacSecret = ctx->keyBlock + macLen;
        ctx->sendKey = ctx->sendMacSecret + macLen + keyLen;
    } else {
        ctx->sendMacSecret = ctx->keyBlock;
        ctx->sendKey = ctx->sendMacSecret + macLen * 2;
        ctx->recvMacSecret = ctx->keyBlock + macLen;
        ctx->recvKey = ctx->recvMacSecret + macLen + keyLen;
    }
    func_020929AC(ctx->recvRc4, ctx->recvKey, 16);
    func_020929AC(ctx->sendRc4, ctx->sendKey, 16);
}
