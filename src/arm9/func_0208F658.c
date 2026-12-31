#include "types.h"

// Only the fields this function touches, at the ROM's offsets.
typedef struct SslCtx0208F658 {
    u8 pad_000[0x1d4];
    u8 *recvMacSecret;        // 0x1d4
    u8 pad_1d8[0x2e4 - 0x1d8];
    u8 recvSeqNum[8];         // 0x2e4
    u8 pad_2ec[0x454 - 0x2ec];
    u8 isServer;              // 0x454
    u8 state;                 // 0x455
    u8 recordReady;           // 0x456
    u8 pad_457[0x824 - 0x457];
    u8 *record;               // 0x824
    u32 recordSize;           // 0x828
    u32 recordOffset;         // 0x82c
} SslCtx0208F658;

extern void (*g_arm9_021F3490)(void *);

u32 func_0208FB78(SslCtx0208F658 *ctx, u8 *record);
void func_02007528(void *dst, u8 val, s32 len);
void func_02090640(SslCtx0208F658 *ctx, u8 *p);
void func_0209008C(SslCtx0208F658 *ctx, u8 *p);
void func_02090884(SslCtx0208F658 *ctx, u8 *p);
void func_0209094C(SslCtx0208F658 *ctx, u8 *p);
void func_0208FDF4(SslCtx0208F658 *ctx, u8 *p);
void func_0208F8B4(SslCtx0208F658 *ctx, u8 *p, u32 len);

// parse_record_in_buf (pokebw2 / hgss libCPS template, ROM-side ordering)
void func_arm9_0208F658(SslCtx0208F658 *ctx, u8 *record)
{
    u8 *p;
    s32 length;
    s32 type;

    if (ctx->state == 9) {
        g_arm9_021F3490(record);
        return;
    }
    length = (record[3] << 8) + record[4] + 5;
    type = record[0];
    if ((((u8)(ctx->state + 0x100 - 7) <= 1) && type != 21) || (type == 21 && (u32)length > 7)) {
        length = func_0208FB78(ctx, record);
    }
    p = record + 5;
    length -= 5;
    switch (type) {
    case 20:
        if (ctx->recvMacSecret == NULL) {
            ctx->state = 9;
        } else {
            func_02007528(ctx->recvSeqNum, 0, 8);
            ctx->state = 7;
        }
        break;
    case 21:
        if (*p == 2) {
            ctx->state = 9;
        }
        break;
    case 22:
        do {
            s32 message = p[0];
            u32 size = (p[1] << 16) + (p[2] << 8) + p[3];
            p += 4;
            switch (message) {
            case 1:
                if (ctx->isServer && ctx->state == 0) {
                    func_02090640(ctx, p);
                }
                break;
            case 16:
                func_0209008C(ctx, p);
                break;
            case 2:
                func_02090884(ctx, p);
                break;
            case 11:
                func_0209094C(ctx, p);
                break;
            case 14:
                ctx->state = 4;
                break;
            case 20:
                func_0208FDF4(ctx, p);
                break;
            default:
                ctx->state = 9;
                break;
            }
            func_0208F8B4(ctx, p - 4, size + 4);
            p += size;
            length -= size + 4;
            if (!length) {
                break;
            }
        } while (ctx->state != 9);
        break;
    case 23:
        ctx->record = record;
        ctx->recordOffset = 5;
        ctx->recordSize = length + 5;
        ctx->recordReady = 1;
        return;
    default:
        ctx->state = 9;
        break;
    }
    g_arm9_021F3490(record);
}
