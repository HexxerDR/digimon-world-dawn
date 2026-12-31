#include "types.h"

typedef struct {
    u8 pad0[8];
    s16 h8;
    s16 ha;
} Cur02296F6C;

typedef struct {
    u8 pad0[0x1c4];
    s32 w1c4;
    u8 pad1c8[0x320 - 0x1c8];
    s32 w320;
    u8 pad324[0x348 - 0x324];
    s32 w348;
} Win02296F6C;

typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u8 pad1e[6];
    Win02296F6C *w24;
    Cur02296F6C *w28;
} Obj02296F6C;

typedef struct {
    u8 pad0[0x54];
    u8 b54;
    u8 b55;
    u8 b56;
    u8 b57;
    u8 b58;
    s8 b59;
    s8 b5a;
} Ctx02296F6C;

extern s32 g_022A4828[];

Obj02296F6C *func_02082478(s32);
s32 func_020824B8(Ctx02296F6C *);
void sub_02073f5c(s32, s32);
void sub_0208118c(void);
void sub_0208119c(void);
void sub_0202b7fc(s32, s32);
void sub_02002860(s32, s32, s32, s32, s32);
void sub_0229a9f4(u8, u8, u8, u8, u8, u8);
void sub_020742d0(s32 *, u8, s32);
s32 sub_02032ae4(s32);
void sub_02296690(void);
void sub_0229ac84(void);
void sub_0207C034(s32, s16, s16);
u32 func_02080ABC(void);
s32 sub_020801a8(s32, s32, s32, s32);
void sub_0204bfa4(s32);
s32 sub_0202bf7c(u16);
void func_0204C8AC(s32, s16, s16);
s32 sub_02073fc0(s32);
s32 sub_0202b828(s32);
void sub_02073e78(s32, s16);
void sub_02033028(s32, s16);

void func_ov07_02296F6C(s32 sel, s32 unused, Ctx02296F6C *ctx)
{
    s32 r4;
    Obj02296F6C *obj;
    s32 n;
    s32 i;
    s32 v;
    s32 arr[3];

    obj = func_02082478(g_022A4828[0]);
    r4 = func_020824B8(ctx);
    if (ctx->b56 == 1) {
        sel = obj->w28->h8;
        obj->w28->h8 = -1;
    }
    sub_02073f5c(0, 1);
    sub_02073f5c(1, 1);
    sub_02073f5c(2, 1);
    sub_02073f5c(3, 1);
    sub_02073f5c(4, 1);
    sub_02073f5c(5, 1);
    sub_0208118c();
    sub_0208119c();

    switch (sel) {
    case 0:
        if (obj->w28->h8 == sel) {
            break;
        }
        ctx->b54 = 4;
        for (n = 0; n < 2; n++) {
            if (ctx->b54 & 0x10) {
                break;
            }
            ctx->b54 <<= 1;
        }
        if (n == 2) {
            obj->w28->ha = obj->w28->h8;
            obj->w28->h8 = sel;
        } else if (n == 1) {
            sub_0202b7fc(1, r4);
            obj->w28->ha = obj->w28->h8;
            obj->w28->h8 = 1;
        } else {
            sub_0202b7fc(2, r4);
            obj->w28->ha = obj->w28->h8;
            obj->w28->h8 = 2;
        }
        ctx->b56 = 1;
        break;
    case 1:
        if (obj->w28->h8 == sel) {
            break;
        }
        ctx->b54 = 4;
        for (n = 0; n < 1; n++) {
            if (ctx->b54 & 0x10) {
                break;
            }
            ctx->b54 <<= 1;
        }
        if (n == 1) {
            obj->w28->ha = obj->w28->h8;
            obj->w28->h8 = sel;
        } else {
            sub_0202b7fc(2, r4);
            obj->w28->ha = obj->w28->h8;
            obj->w28->h8 = 2;
        }
        ctx->b56 = 1;
        break;
    case 2:
        if (obj->w28->h8 == sel) {
            break;
        }
        ctx->b54 = 4;
        obj->w28->ha = obj->w28->h8;
        obj->w28->h8 = sel;
        ctx->b56 = 1;
        break;
    case 3:
        if (obj->w28->h8 == sel) {
            break;
        }
        ctx->b54 = 4;
        for (n = 0; n < 1; n++) {
            if (ctx->b54 & 1) {
                break;
            }
            ctx->b54 >>= 1;
        }
        if (n == 1) {
            obj->w28->ha = obj->w28->h8;
            obj->w28->h8 = sel;
        } else {
            sub_0202b7fc(2, r4);
            obj->w28->ha = obj->w28->h8;
            obj->w28->h8 = 2;
        }
        ctx->b56 = 1;
        break;
    case 4:
        if (obj->w28->h8 == sel) {
            break;
        }
        ctx->b54 = 4;
        for (n = 0; n < 2; n++) {
            if (ctx->b54 & 1) {
                break;
            }
            ctx->b54 >>= 1;
        }
        if (n == 2) {
            obj->w28->ha = obj->w28->h8;
            obj->w28->h8 = sel;
        } else if (n == 1) {
            sub_0202b7fc(3, r4);
            obj->w28->ha = obj->w28->h8;
            obj->w28->h8 = 3;
        } else {
            sub_0202b7fc(2, r4);
            obj->w28->ha = obj->w28->h8;
            obj->w28->h8 = 2;
        }
        ctx->b56 = 1;
        break;
    case 5:
        if (obj->w28->h8 == sel) {
            break;
        }
        ctx->b54 = 4;
        for (n = 0; n < 1; n++) {
            if (ctx->b54 & 8) {
                break;
            }
            ctx->b54 <<= 1;
        }
        if (n == 1) {
            obj->w28->ha = obj->w28->h8;
            obj->w28->h8 = sel;
        } else {
            sub_0202b7fc(6, r4);
            obj->w28->ha = obj->w28->h8;
            obj->w28->h8 = 6;
        }
        ctx->b56 = 1;
        break;
    case 6:
        if (obj->w28->h8 == sel) {
            break;
        }
        ctx->b54 = 4;
        obj->w28->ha = obj->w28->h8;
        obj->w28->h8 = sel;
        ctx->b56 = 1;
        break;
    case 7:
        if (obj->w28->h8 == sel) {
            break;
        }
        ctx->b54 = 4;
        for (n = 0; n < 1; n++) {
            if (ctx->b54 & 2) {
                break;
            }
            ctx->b54 >>= 1;
        }
        if (n == 1) {
            obj->w28->ha = obj->w28->h8;
            obj->w28->h8 = sel;
        } else {
            sub_0202b7fc(6, r4);
            obj->w28->ha = obj->w28->h8;
            obj->w28->h8 = 6;
        }
        ctx->b56 = 1;
        break;
    }

    if (ctx->b56 == 1) {
        ctx->b56 = 0;
        sub_02002860(0x4000050, 8, 0x17, 0xa, 0xc);
        if (obj->w28->h8 < 5) {
            sub_0229a9f4(0, 0, 0, 0, 0, 1);
            sub_0229a9f4(ctx->b54 & 0x10, ctx->b54 & 8, ctx->b54 & 4, ctx->b54 & 2, ctx->b54 & 1, 0);
            sub_020742d0(arr, ctx->b54, 0);
            for (i = 0; i < 3; i++) {
                v = sub_02032ae4(arr[i]);
                obj->w24->w1c4 = v;
                if (v != 0) {
                    break;
                }
            }
            sub_02296690();
            sub_0229ac84();
        } else {
            sub_0229a9f4(0, 0, 0, 0, 0, 0);
            sub_0229a9f4(ctx->b54 & 0x10, ctx->b54 & 8, ctx->b54 & 4, ctx->b54 & 2, ctx->b54 & 1, 1);
            sub_020742d0(arr, ctx->b54, 1);
            for (i = 0; i < 3; i++) {
                v = sub_02032ae4(arr[i]);
                obj->w24->w1c4 = v;
                if (v != 0) {
                    break;
                }
            }
            sub_02296690();
            sub_0229ac84();
        }
        sub_0207C034(obj->w24->w320, obj->w28->h8, -1);
    }

    switch (ctx->b57) {
    case 0:
        if ((func_02080ABC() & 1) || sub_020801a8(0x38, 0xa8, 0x38, 0x10) != 0) {
            if (obj->w24->w1c4 != 0) {
                sub_0204bfa4(1);
                obj->h1c = 0x3f2;
            }
        } else if ((func_02080ABC() & 0x400) || sub_0202bf7c(obj->w24->w348) != 0) {
            if (obj->w24->w1c4 != 0) {
                sub_0204bfa4(1);
                ctx->b58 = obj->w28->h8;
                ctx->b57 = 0xa;
            }
        } else if ((func_02080ABC() & 2) || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
            sub_0204bfa4(3);
            obj->h1c = 0x2332;
        }
        break;

    case 0xa:
        ctx->b59 += ctx->b5a;
        func_0204C8AC(((sub_02073fc0(ctx->b58) + 5) << 4) + 0x900, 0x10, ctx->b59);
        if (ctx->b59 >= 0x10 || ctx->b59 <= 0) {
            ctx->b5a *= -1;
        }
        if ((func_02080ABC() & 0x400) || sub_0202b828(r4) != 0) {
            if (ctx->b58 < 5) {
                if (obj->w28->h8 < 5) {
                    sub_0204bfa4(1);
                    func_0204C8AC(((sub_02073fc0(ctx->b58) + 5) << 4) + 0x900, 0x10, 0);
                    sub_02073e78(ctx->b58, obj->w28->h8);
                    sub_02033028(ctx->b58, obj->w28->h8);
                    ctx->b57 = 0;
                    ctx->b56 = 1;
                    ctx->b59 = 0;
                    ctx->b5a = 1;
                } else if (obj->w24->w1c4 != 0) {
                    sub_0204bfa4(1);
                    func_0204C8AC(((sub_02073fc0(ctx->b58) + 5) << 4) + 0x900, 0x10, 0);
                    sub_02073e78(ctx->b58, obj->w28->h8);
                    sub_02033028(ctx->b58, obj->w28->h8);
                    ctx->b57 = 0;
                    ctx->b56 = 1;
                    ctx->b59 = 0;
                    ctx->b5a = 1;
                }
            } else if (obj->w28->h8 < 5) {
                if (obj->w24->w1c4 != 0) {
                    sub_0204bfa4(1);
                    func_0204C8AC(((sub_02073fc0(ctx->b58) + 5) << 4) + 0x900, 0x10, 0);
                    sub_02073e78(ctx->b58, obj->w28->h8);
                    sub_02033028(ctx->b58, obj->w28->h8);
                    ctx->b57 = 0;
                    ctx->b56 = 1;
                    ctx->b59 = 0;
                    ctx->b5a = 1;
                }
            }
        } else if ((func_02080ABC() & 2) || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
            sub_0204bfa4(3);
            func_0204C8AC(((sub_02073fc0(ctx->b58) + 5) << 4) + 0x900, 0x10, 0);
            ctx->b57 = 0;
            ctx->b56 = 1;
            ctx->b59 = 0;
            ctx->b5a = 1;
        }
        break;
    }
}
