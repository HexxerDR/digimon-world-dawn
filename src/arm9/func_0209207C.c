#include "types.h"

void func_020075BC(u8 *src, u8 *dst, s32 n);
void func_02092194(void *ctx, u8 *block);

// Local layout: bit count high at 0x14, low at 0x18, 64-byte buffer at 0x1c
struct Sha1Ctx {
    u8 pad[0x14];
    u32 countHi;
    u32 countLo;
    u8 buffer[64];
};

// Template: CPSi_sha1_calc (pokebw2 sha1.c:143), field offsets from the ROM listing
void func_arm9_0209207C(struct Sha1Ctx *context, u8 *data, u32 len)
{
    u32 space;
    u32 index;
    u32 i;

    index = (context->countLo >> 3) & 0x3f;
    if ((context->countLo += len << 3) < (len << 3)) {
        context->countHi++;
    }
    context->countHi += len >> 29;

    space = 64 - index;
    if (len >= space) {
        func_020075BC(data, &context->buffer[index], space);
        index = 0;
        func_02092194(context, context->buffer);
        for (i = space; i + 0x3f < len; i += 64) {
            func_02092194(context, data + i);
        }
    } else {
        i = 0;
    }

    func_020075BC(data + i, &context->buffer[index], len - i);
}
