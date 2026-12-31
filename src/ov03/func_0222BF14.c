#include "types.h"

typedef struct {
    u32 state[4];
    u32 count[2];
    u8 buffer[64];
} Ov03HashCtx2;

void func_0222B688(u8 *dst, u32 *src, u32 size);
void func_0222B624(void *dst, s32 value, u32 count);
void func_0222BF70(void *ctx, const void *data, u32 len);

extern u8 data_0225037C[];

void func_ov03_0222BF14(u8 *out, Ov03HashCtx2 *ctx)
{
    u8 bits[12];
    u32 index;
    u32 padLen;

    func_0222B688(bits, ctx->count, 8);
    index = (ctx->count[0] >> 3) & 0x3f;
    if (index < 56) {
        padLen = 56 - index;
    } else {
        padLen = 120 - index;
    }
    func_0222BF70(ctx, data_0225037C, padLen);
    func_0222BF70(ctx, bits, 8);
    func_0222B688(out, ctx->state, 0x10);
    func_0222B624(ctx, 0, 0x58);
}
