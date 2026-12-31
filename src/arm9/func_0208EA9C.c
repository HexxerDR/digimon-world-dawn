#include "types.h"

// Only the fields this function touches, at the ROM's offsets.
typedef struct Ssl0208EA9C {
    u8 secret[0x30];          // 0x00 (pre-master secret; type/version at 0 and 1, random from 2)
    u8 pad_30[0x455 - 0x30];
    u8 state;                 // 0x455
    u8 pad_456[0x494 - 0x456];
    u8 modulus[0x594 - 0x494];       // 0x494
    u32 modulusLen;                  // 0x594
    u8 exponent[0x5a0 - 0x598];      // 0x598
    u32 exponentLen;                 // 0x5a0
} Ssl0208EA9C;

typedef struct Socket0208EA9C {
    u8 pad_00[0xc];
    Ssl0208EA9C *ssl;         // 0x0c
} Socket0208EA9C;

extern u8 *(*data_021F3464)(u32);
extern void (*g_arm9_021F3490)(void *);

void func_0208F350(void *dst, s32 len);
void func_020075BC(const void *src, void *dst, u32 len);
void func_02092AC0(u16 *dst, u8 *src, s32 len, s32 n);
u32 func_0209165C(void);
void func_02092FEC(u16 *digits, u16 *base, u16 *exponent, s32 n, u16 *modulus);
void func_02091624(u32 priority);
s32 func_02086CE8(u8 *p, u32 a, u32 b, u32 c, u8 *st);
void func_0208F8B4(Ssl0208EA9C *ssl, u8 *p, u32 len);

// send_client_key_exchange (pokebw2 / hgss template, ROM-side ordering)
void func_arm9_0208EA9C(Socket0208EA9C *soc)
{
    Ssl0208EA9C *ctx;
    u16 *digits;
    u16 *base;
    u16 *exponent;
    u16 *modulus;
    int n;
    int i;
    u8 *padded;
    int len;
    u8 *packet;
    u8 *out;
    u32 priority;
    ctx = soc->ssl;
    ctx->secret[0] = 3;
    ctx->secret[1] = 0;
    func_0208F350(ctx->secret + 2, 0x2e);
    len = ctx->modulusLen;
    n = (len * 2) / 2;
    padded = data_021F3464(len);
    if (padded == NULL) {
        ctx->state = 9;
        return;
    }
    padded[0] = 0;
    padded[1] = 2;
    func_0208F350(padded + 2, len - 0x33);
    padded[len - 0x31] = 0;
    func_020075BC(ctx->secret, padded + len - 0x30, 0x30);
    digits = (u16 *)data_021F3464(n * 8);
    if (digits == NULL) {
        g_arm9_021F3490(padded);
        ctx->state = 9;
        return;
    }
    base = digits + n;
    exponent = base + n;
    modulus = exponent + n;
    func_02092AC0(base, padded, len, n);
    func_02092AC0(exponent, ctx->exponent, ctx->exponentLen, n);
    func_02092AC0(modulus, ctx->modulus, len, n);
    priority = func_0209165C();
    func_02092FEC(digits, base, exponent, n, modulus);
    func_02091624(priority);
    packet = data_021F3464(len + 0x49);
    if (packet == NULL) {
        g_arm9_021F3490(padded);
        g_arm9_021F3490(digits);
        ctx->state = 9;
        return;
    }
    packet[0] = 0x16;
    packet[1] = 3;
    packet[2] = 0;
    packet[3] = (len + 4) >> 8;
    packet[4] = len + 4;
    packet[5] = 0x10;
    packet[6] = len >> 16;
    packet[7] = len >> 8;
    packet[8] = len;
    out = packet + 9;
    if (len & 1)
        *out++ = digits[len / 2];
    for (i = len / 2 - 1; i >= 0; i--) {
        *out++ = digits[i] >> 8;
        *out++ = digits[i];
    }
    func_02086CE8(packet, len + 9, 0, 0, (u8 *)soc);
    func_0208F8B4(ctx, packet + 5, len + 4);
    g_arm9_021F3490(packet);
    g_arm9_021F3490(digits);
    g_arm9_021F3490(padded);
}