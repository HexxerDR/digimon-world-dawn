#include "types.h"

s32 func_0201DCC0(void *a, void *b);

struct Ctx {
    u8 pad[0x814];
    void **list;
    s32 count;
};

struct Ca {
    void *dn;
};

// Template: get_rootCA (pokebw2 ssl.c:287; field offsets from the ROM listing)
void *func_arm9_02091598(struct Ctx *ctx, void *name)
{
    s32 i = 0;
    void **list;
    s32 count = ctx->count;

    if (count > 0) {
        list = ctx->list;
        do {
            struct Ca *param = list[i];
            if (func_0201DCC0(param->dn, name) == 0) {
                return list[i];
            }
            i++;
        } while (i < count);
    }
    return NULL;
}
