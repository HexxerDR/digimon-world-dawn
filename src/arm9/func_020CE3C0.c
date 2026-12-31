#include "types.h"
#include "arm9_bb.h"

typedef struct {
    s32 w0;
    u8 pad4[0x18];
    s8 b1c;
    u8 pad1d[0x13];
    s32 a30[8];
} Obj020CE3C0;

typedef struct {
    s32 w0;
    u16 h4;
} Ent020CE3C0;

typedef struct {
    u16 h0;
    u8 pad2[4];
    s16 h6;
} Rec020CE3C0;

extern s32 sub_020cd0cc(s32, s32);
extern Ent020CE3C0 *sub_020cdda0(s32, s32);
extern Rec020CE3C0 *sub_020ce9f4(u16);

s32 func_arm9_020CE3C0(Obj020CE3C0 *o, s32 b, s32 *out)
{
    s32 i;
    s32 j;
    s32 k;
    s32 sum;
    Ent020CE3C0 *e;
    Rec020CE3C0 *r;

    if (o == 0 || o->w0 == 0) {
        return 0;
    }
    i = 0;
    do {
        out[i] = sub_020cd0cc(o->b1c, i);
        i++;
    } while (i < 8);
    i = 0;
    do {
        if (o->a30[i] == 0) {
            break;
        }
        e = sub_020cdda0(b, o->a30[i]);
        if (e == 0 || e->w0 == 0) {
            break;
        }
        r = sub_020ce9f4(e->h4);
        if (r == 0) {
            break;
        }
        switch (r->h0) {
        case 0x312:
            out[0] = out[0] + r->h6;
            break;
        case 0x313:
            out[1] = out[1] + r->h6;
            break;
        case 0x314:
            out[2] = out[2] + r->h6;
            break;
        case 0x315:
            out[3] = out[3] + r->h6;
            break;
        case 0x316:
            out[4] = out[4] + r->h6;
            break;
        case 0x317:
            out[5] = out[5] + r->h6;
            break;
        case 0x318:
            out[6] = out[6] + r->h6;
            break;
        case 0x319:
            out[7] = out[7] + r->h6;
            break;
        case 0x31a:
            j = 0;
            do {
                out[j] = out[j] + r->h6;
                j++;
            } while (j < 8);
            break;
        }
        i++;
    } while (i < 8);
    sum = 0;
    k = 0;
    do {
        sum += out[k];
        k++;
    } while (k < 8);
    return sum;
}
