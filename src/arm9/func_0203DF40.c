#include "types.h"
#include "arm9_d.h"

typedef struct {
    u32 flags;
    u32 w4;
    u32 w8;
    u16 hc;
    s16 he;
    u32 w10[6];
} Fmt0203DF40;

extern s32 sub_02052420(u16, u16);
extern s32 sub_020523cc(s32, u16);
extern void sub_02052174(Fmt0203DF40 *, s32);

s32 func_arm9_0203DF40(u16 *str, Fmt0203DF40 *src, u32 mode)
{
    Fmt0203DF40 f;
    s16 sum;
    s16 j;
    u32 ok;

    f = *src;
    mode = mode & 0x10000;
    j = 0;
    sum = 0;
    ok = 1;
    do {
        switch (str[j]) {
        case 0:
            if (j == 0 || mode != 0) {
                if (f.flags & 1) {
                    sum += sub_02052420(f.hc, str[j]);
                } else {
                    sum += sub_020523cc(f.hc, str[j]);
                }
                sum += f.he;
            } else {
                ok = 0;
            }
            j++;
            break;
        case 0xfffd:
        case 0xfffe:
        case 0xffff:
            ok = 0;
            break;
        case 0xffe6:
        case 0xffe8:
        case 0xffe9:
        case 0xffea:
        case 0xffeb:
        case 0xffee:
        case 0xfff0:
        case 0xfff1:
        case 0xfff2:
        case 0xfff3:
        case 0xfff4:
        case 0xfff5:
        case 0xfff6:
        case 0xfff7:
        case 0xfff8:
            j++;
            break;
        case 0xffef:
            if (f.hc == 1) {
                sub_02052174(&f, 2);
            } else {
                sub_02052174(&f, 1);
            }
            j++;
            break;
        default:
            if (f.flags & 1) {
                sum += sub_02052420(f.hc, str[j]);
            } else {
                sum += sub_020523cc(f.hc, str[j]);
            }
            sum += f.he;
            j++;
            break;
        }
    } while (ok != 0);
    return sum;
}
