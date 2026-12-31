#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family: one-shot hash (init, update, final over a 0x58-byte context). */
void func_0222BFF0(void *ctx);
void func_0222BF70(void *ctx, const void *data, u32 len);
void func_0222BF14(void *out, void *ctx);

void func_ov03_0222B5F8(void *out, const void *data, u32 len) {
    u8 ctx[0x58];
    func_0222BFF0(ctx);
    func_0222BF70(ctx, data, len);
    func_0222BF14(out, ctx);
}
