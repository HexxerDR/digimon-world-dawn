#include "types.h"

typedef struct {
    u32 state[4];
    u32 count[2];
    u8 buffer[64];
} Ov03HashCtx3;

void func_0222B63C(void *dst, const void *src, u32 n);
void func_0222B6B8(void *ctx, const void *block);

void func_ov03_0222BF70(Ov03HashCtx3 *ctx, const u8 *input, u32 len)
{
    u32 index;
    u32 partLen;
    u32 i;

    index = (ctx->count[0] >> 3) & 0x3f;
    ctx->count[0] += len << 3;
    if (ctx->count[0] < (len << 3)) {
        ctx->count[1]++;
    }
    ctx->count[1] += len >> 29;

    partLen = 64 - index;
    if (len >= partLen) {
        func_0222B63C(ctx->buffer + index, input, partLen);
        func_0222B6B8(ctx, ctx->buffer);
        for (i = partLen; i + 63 < len; i += 64) {
            func_0222B6B8(ctx, input + i);
        }
        index = 0;
    } else {
        i = 0;
    }
    func_0222B63C(ctx->buffer + index, input + i, len - i);
}
