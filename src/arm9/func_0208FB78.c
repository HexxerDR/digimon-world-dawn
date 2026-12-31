#include "types.h"

// Only the fields this function touches, at the ROM's offsets.
typedef struct SslCtx0208FB78 {
    u8 pad_00[0x32];
    u16 cipherSuite;          // 0x32
    u8 pad_34[0x1d4 - 0x34];
    u8 *readMacSecret;        // 0x1d4
    u8 pad_1d8[0x2e4 - 0x1d8];
    u8 readSeqNum[8];         // 0x2e4
    u8 pad_2ec[0x348 - 0x2ec];
    u8 sha1Snapshot[0x3fc - 0x348];  // 0x348
    u8 md5Snapshot[0x58];            // 0x3fc
    u8 pad_454;
    u8 state;                 // 0x455
} SslCtx0208FB78;

s32 func_0208FDB4(void *ctx, u8 *data, s32 len);
void func_02091AFC(void *hash);
void func_02091A3C(void *hash, u8 *data, s32 len);
void func_02007528(void *dst, u8 val, s32 len);
void func_020919C8(void *hash, u8 *out);
void func_0209213C(void *hash);
void func_0209207C(void *hash, u8 *data, s32 len);
void func_02092008(void *hash, u8 *digest);
s32 func_0201A1C0(void *a, void *b, s32 n);
void func_0208FDD0(u8 *seq);

// make_plaintext (pokebw2 / hgss libCPS template): RC4-decrypt a record, check its MAC
u32 func_arm9_0208FB78(SslCtx0208FB78 *ctx, u8 *hdr)
{
    u8 mac[20];
    u8 pad[0x30];
    void *hash;
    s32 len;
    s32 macLen;

    len = func_0208FDB4(ctx, hdr + 5, (hdr[3] << 8) + hdr[4]);
    switch (ctx->cipherSuite) {
    case 4:
        len -= 0x10;
        hdr[3] = len >> 8;
        hdr[4] = len;
        hash = ctx->md5Snapshot;
        func_02091AFC(hash);
        func_02091A3C(hash, ctx->readMacSecret, 0x10);
        func_02007528(pad, 0x36, 0x30);
        func_02091A3C(hash, pad, 0x30);
        func_02091A3C(hash, ctx->readSeqNum, 8);
        func_02091A3C(hash, hdr, 1);
        func_02091A3C(hash, hdr + 3, len + 2);
        func_020919C8(hash, mac);
        func_02091AFC(hash);
        func_02091A3C(hash, ctx->readMacSecret, 0x10);
        func_02007528(pad, 0x5c, 0x30);
        func_02091A3C(hash, pad, 0x30);
        func_02091A3C(hash, mac, 0x10);
        func_020919C8(hash, mac);
        macLen = 0x10;
        break;
    case 5:
        len -= 0x14;
        hdr[3] = len >> 8;
        hdr[4] = len;
        hash = ctx->sha1Snapshot;
        func_0209213C(hash);
        func_0209207C(hash, ctx->readMacSecret, 0x14);
        func_02007528(pad, 0x36, 0x28);
        func_0209207C(hash, pad, 0x28);
        func_0209207C(hash, ctx->readSeqNum, 8);
        func_0209207C(hash, hdr, 1);
        func_0209207C(hash, hdr + 3, len + 2);
        func_02092008(hash, mac);
        func_0209213C(hash);
        func_0209207C(hash, ctx->readMacSecret, 0x14);
        func_02007528(pad, 0x5c, 0x28);
        func_0209207C(hash, pad, 0x28);
        func_0209207C(hash, mac, 0x14);
        func_02092008(hash, mac);
        macLen = 0x14;
        break;
    }
    if (func_0201A1C0(hdr + 5 + len, mac, macLen) != 0) {
        ctx->state = 9;
    }
    func_0208FDD0(ctx->readSeqNum + 8);
    return len + 5;
}
