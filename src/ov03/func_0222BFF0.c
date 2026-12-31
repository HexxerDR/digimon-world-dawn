#include "types.h"

typedef struct {
    u32 state[4];
    u32 count[2];
} Ov03HashCtx;

void func_ov03_0222BFF0(Ov03HashCtx *ctx)
{
    ctx->count[0] = ctx->count[1] = 0;
    ctx->state[0] = 0x67452301;
    ctx->state[1] = 0xefcdab89;
    ctx->state[2] = 0x98badcfe;
    ctx->state[3] = 0x10325476;
}
