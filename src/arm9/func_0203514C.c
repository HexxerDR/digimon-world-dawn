#include "types.h"

typedef struct {
    s32 v[30];
} Tbl30;

extern Tbl30 g_arm9_02101098;
extern s32 sub_020357c8(s32, u8 *);
extern s32 sub_020357e8(s32, u8 *);

#define FS32(p, o) (*(s32 *)((p) + (o)))
#define FS16(p, o) (*(s16 *)((p) + (o)))
#define FU8(p, o)  (*(u8 *)((p) + (o)))

s32 func_arm9_0203514C(s32 kind, s32 val, u8 *p, u8 *q)
{
    s32 r = 0;
    Tbl30 tbl = g_arm9_02101098;
    s32 i;
    s32 sum;
    u16 *a;
    u16 *b;

    if (p == NULL) {
        return 0;
    }

    switch (kind) {
    case 0:
        r = 1;
        break;
    case 1:
        if (FS16(p, 0x76) >= val) r = 1;
        break;
    case 2:
        if (FS32(p, 0x80) >= val) r = 1;
        break;
    case 3:
        if (FS32(p, 0x84) >= val) r = 1;
        break;
    case 4:
        if (FS32(p, 0x90) >= val) r = 1;
        break;
    case 5:
        if (FS32(p, 0x88) >= val) r = 1;
        break;
    case 6:
        if (FS32(p, 0x94) >= val) r = 1;
        break;
    case 7:
        if (FS32(p, 0x8c) >= val) r = 1;
        break;
    case 8:
        if (FS32(p, 0x7c) >= val) r = 1;
        break;
    case 9:
        if (FS32(p, 0x78) >= val) r = 1;
        break;
    case 10:
        sum = FS32(p, 0x80) + FS32(p, 0x84);
        sum += FS32(p, 0x90);
        sum += FS32(p, 0x88);
        sum += FS32(p, 0x94);
        sum += FS32(p, 0x8c);
        sum += FS32(p, 0x7c);
        sum += FS32(p, 0x78);
        if (sum >= val) r = 1;
        break;
    case 11:
        if (FS32(p, 0x40) >= val) r = 1;
        break;
    case 12:
        if (FS16(p, 0x46) >= val) r = 1;
        break;
    case 13:
        if (FS16(p, 0x48) >= val) r = 1;
        break;
    case 14:
        if (FS16(p, 0x4a) >= val) r = 1;
        break;
    case 15:
        if (FS16(p, 0x4c) >= val) r = 1;
        break;
    case 16:
        if (FS16(p, 0x4e) >= val) r = 1;
        break;
    case 17:
        if (FS16(p, 0x52) >= val) r = 1;
        break;
    case 20:
        if (FS16(p, 0x70) >= val) r = 1;
        break;
    case 21:
        if (FS16(p, 0x70) <= val) r = 1;
        break;
    case 22:
        if (FU8(p, 0x1a) == 2) r = 1;
        break;
    case 23:
        if (FU8(p, 0x1a) == 3) r = 1;
        break;
    case 24:
        if (FU8(p, 0x1a) == 6) r = 1;
        break;
    case 25:
        if (FU8(p, 0x1a) == 4) r = 1;
        break;
    case 26:
        if (FU8(p, 0x1a) == 7) r = 1;
        break;
    case 27:
        if (FU8(p, 0x1a) == 5) r = 1;
        break;
    case 28:
        if (FU8(p, 0x1a) == 1) r = 1;
        break;
    case 29:
        if (FU8(p, 0x1a) == 0) r = 1;
        break;
    case 30:
        if (FU8(p, 0x1d) == 0) r = 1;
        break;
    case 31:
        if (FU8(p, 0x1d) == 1) r = 1;
        break;
    case 32:
        if (FU8(p, 0x1d) == 2) r = 1;
        break;
    case 33:
        if (FU8(p, 0x1d) == 3) r = 1;
        break;
    case 34:
        if (FU8(p, 0x1d) == 4) r = 1;
        break;
    case 35:
        if (FU8(p, 0x1d) == 5) r = 1;
        break;
    case 36:
        if (FU8(p, 0x1d) == 6) r = 1;
        break;
    case 37:
        if (FU8(p, 0x1d) == 7) r = 1;
        break;
    case 38:
        if (q != NULL) {
            a = (u16 *)(p + 8);
            b = (u16 *)(q + 8);
            i = 0;
            if (a[0] != 0xffff) {
                do {
                    if (a[i] != b[i]) {
                        break;
                    }
                    i++;
                } while (a[i] != 0xffff);
            }
            if (a[i] == 0xffff && b[i] == 0xffff) {
                r = 1;
            }
        }
        break;
    case 39:
        if (q != NULL) {
            if (!sub_020357c8(-1, p) && !sub_020357c8(-1, q)) {
                if (sub_020357c8(FS16(p, 0x12c), q) || sub_020357c8(FS16(p, 0x134), q)) {
                    r = 1;
                }
            }
        }
        break;
    case 40:
        if (q != NULL) {
            if (!sub_020357e8(-1, p) && !sub_020357e8(-1, q)) {
                if (sub_020357e8(FS16(p, 0x13c), q) || sub_020357e8(FS16(p, 0x144), q)
                    || sub_020357e8(FS16(p, 0x14c), q) || sub_020357e8(FS16(p, 0x154), q)) {
                    r = 1;
                }
            }
        }
        break;
    case 41:
        if (q != NULL) {
            if (!sub_020357c8(-1, p) && !sub_020357e8(-1, p) && !sub_020357c8(-1, q)
                && !sub_020357e8(-1, q)) {
                if (sub_020357c8(FS16(p, 0x12c), q) || sub_020357c8(FS16(p, 0x134), q)) {
                    if (sub_020357e8(FS16(p, 0x13c), q) || sub_020357e8(FS16(p, 0x144), q)
                        || sub_020357e8(FS16(p, 0x14c), q) || sub_020357e8(FS16(p, 0x154), q)) {
                        r = 1;
                    }
                }
            }
        }
        break;
    case 42: case 43: case 44: case 45: case 46: case 47: case 48: case 49:
    case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57:
    case 58: case 59: case 60: case 61: case 62: case 63: case 64: case 65:
    case 66: case 67: case 68: case 69: case 70: case 71:
        if (q != NULL) {
            if (FS32(p, 4) == tbl.v[kind - 42]) {
                r = 1;
            }
        }
        break;
    default:
        break;
    }

    return r;
}
