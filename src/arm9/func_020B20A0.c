#include "types.h"

void sub_0201a154(u8 *, s32, s32);
void sub_020bc8a8(void *, void *);
void *sub_020b9dec(void *, s32);
void sub_02019ad4(void *, void *, s32, s32);
void sub_020bcd98(u8 *, u8 *, s32);
extern u8 data_0212B4BC[];
extern u8 data_0212B4CC[];
extern u8 data_0212B4DC[];
extern u8 data_0212B4E8[];

typedef struct {
    s32 f00;
    s32 f04;
    u8 *f08;
    u8 *f0c;
    s32 f10;
    s32 f14;
} SrcS;

typedef struct {
    s32 f00;
    u8 pad04[4];
    SrcS *src;
} RecS;

typedef struct {
    u8 pad0[0x108];
    s32 f108;
    u8 pad1[0x430 - 0x10c];
    s32 f430;
} ObjS;

typedef struct {
    ObjS *obj;
} CtxS;

typedef struct {
    s32 f00;
    s32 f04;
    u8 buf1[0x100];
    u8 buf2[0x100];
    s32 f208;
    s32 f20c;
} OutS;

s32 func_arm9_020B20A0(CtxS *ctx, s32 idx, OutS *out)
{
    ObjS *obj;
    RecS *rec;
    SrcS *src;
    s32 lim;

    if (ctx == 0 || (obj = ctx->obj) == 0) {
        return 2;
    }
    if (obj->f108 != 0) {
        sub_0201a154((u8 *)out, 0, 0x210);
        return 0;
    }
    if (out == 0) {
        sub_020bc8a8(ctx, data_0212B4BC);
        return 2;
    }
    lim = obj->f430;
    if (idx < 0 || idx >= lim) {
        sub_020bc8a8(ctx, data_0212B4CC);
        return 2;
    }
    rec = (RecS *)sub_020b9dec(ctx, idx);
    if (rec == 0) {
        sub_020bc8a8(ctx, data_0212B4CC);
        return 2;
    }
    src = rec->src;
    if (src == 0) {
        sub_02019ad4(data_0212B4DC, data_0212B4E8, 0, 0x5cf);
    }
    out->f00 = rec->f00;
    out->f04 = src->f04;
    if (src->f08 != 0) {
        sub_020bcd98(out->buf1, src->f08, 0x100);
    } else {
        *src->f08 = 0;
    }
    if (src->f0c != 0) {
        sub_020bcd98(out->buf2, src->f0c, 0x100);
    } else {
        *src->f0c = 0;
    }
    out->f208 = src->f10;
    out->f20c = src->f14;
    return 0;
}
