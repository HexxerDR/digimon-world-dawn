#include "types.h"

// Only the fields this function touches, at the ROM's offsets.
typedef struct SslCtx0208F964 {
    u8 pad_00[0x32];
    u16 cipherSuite;          // 0x32
    u8 pad_34[0xbc - 0x34];
    u8 *writeMacSecret;       // 0xbc
    u8 pad_c0[0xc8 - 0xc0];
    u8 writeRc4[0x18];        // 0xc8
    u8 pad_e0[0x1cc - 0xe0];
    u8 writeSeqNum[8];        // 0x1cc
    u8 pad_1d4[0x348 - 0x1d4];
    u8 sha1Snapshot[0x3fc - 0x348];  // 0x348
    u8 md5Snapshot[0x58];            // 0x3fc
} SslCtx0208F964;

void func_02091AFC(void *hash);
void func_02091A3C(void *hash, u8 *data, s32 len);
void func_02007528(void *dst, u8 val, s32 len);
void func_020919C8(void *hash, u8 *out);
void func_0209213C(void *hash);
void func_0209207C(void *hash, u8 *data, s32 len);
void func_02092008(void *hash, u8 *digest);
void func_0209293C(void *rc4, u8 *data, s32 len);
void func_0208FDD0(u8 *seq);

// make_ciphertext (pokebw2 / hgss libCPS template): MAC then RC4 for one record
u32 func_arm9_0208F964(SslCtx0208F964 *ctx, u8 *hdr)
{
    u8 pad[0x30];
    u8 *content;
    u8 *mac;
    s32 len;
    void *hash;

    len = (hdr[3] << 8) + hdr[4];
    content = hdr + 5;
    mac = content + len;
    switch (ctx->cipherSuite) {
    case 4:
        hash = ctx->md5Snapshot;
        func_02091AFC(hash);
        func_02091A3C(hash, ctx->writeMacSecret, 0x10);
        func_02007528(pad, 0x36, 0x30);
        func_02091A3C(hash, pad, 0x30);
        func_02091A3C(hash, ctx->writeSeqNum, 8);
        func_02091A3C(hash, hdr, 1);
        func_02091A3C(hash, hdr + 3, len + 2);
        func_020919C8(hash, mac);
        func_02091AFC(hash);
        func_02091A3C(hash, ctx->writeMacSecret, 0x10);
        func_02007528(pad, 0x5c, 0x30);
        func_02091A3C(hash, pad, 0x30);
        func_02091A3C(hash, mac, 0x10);
        func_020919C8(hash, mac);
        len += 0x10;
        break;
    case 5:
        hash = ctx->sha1Snapshot;
        func_0209213C(hash);
        func_0209207C(hash, ctx->writeMacSecret, 0x14);
        func_02007528(pad, 0x36, 0x28);
        func_0209207C(hash, pad, 0x28);
        func_0209207C(hash, ctx->writeSeqNum, 8);
        func_0209207C(hash, hdr, 1);
        func_0209207C(hash, hdr + 3, len + 2);
        func_02092008(hash, mac);
        func_0209213C(hash);
        func_0209207C(hash, ctx->writeMacSecret, 0x14);
        func_02007528(pad, 0x5c, 0x28);
        func_0209207C(hash, pad, 0x28);
        func_0209207C(hash, mac, 0x14);
        func_02092008(hash, mac);
        len += 0x14;
        break;
    }
    hdr[3] = len >> 8;
    hdr[4] = len;
    func_0209293C(ctx->writeRc4, hdr + 5, len);
    func_0208FDD0(ctx->writeSeqNum + 8);
    return len + 5;
}
