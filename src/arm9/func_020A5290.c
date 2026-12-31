#include "types.h"

typedef struct {
    u8 pad0[4];
    s32 *p4;
    u8 pad8[0xdc];
    s32 we4;
    u8 pade8[0xc];
    s32 af4[8];
    u8 pad114[0x6a];
    u16 h17e;
    u8 pad180[0xc];
    u32 w18c;
    u32 w190;
    u8 b194;
    u8 b195;
    u16 h196;
    s32 w198;
    u32 w19c;
    u8 pad1a0[0x60];
    u32 w200;
    u8 pad204[0xc];
    u32 a210[8];
    u8 pad230[0x60];
    u16 a290[8];
    u8 pad2a0[0x12d];
    u8 b3cd;
} G020A5290;

extern G020A5290 *sub_0209FE30(void);
extern s32 sub_020acf44(s32);
extern s32 sub_020acf88(s32);
extern s32 sub_020ad24c(s32);
extern s32 sub_020acf3c(s32);
extern s32 sub_020acf18(s32);
extern u32 sub_0208dd4c(void);
extern s32 sub_020acf64(s32);
extern s32 sub_0209c01c(s32);
extern s32 sub_020bee10(s32);
extern s32 sub_020a5010(s32, s32, s32, s32, u32 *, s32);
extern s32 sub_020a51d0(u8 *);
extern s32 sub_020bedf8(s32);
extern void sub_0209fed0(s32, s32, s32, u8 *);

s32 func_arm9_020A5290(s32 a, u32 b, s32 c)
{
    u32 tmp[2];
    u8 idx;
    s32 f;
    s32 ret;
    G020A5290 *g;
    u16 w;

    idx = sub_0209FE30()->pad0[0x14];
    ret = 0;
    if (a == 0) {
        b = (sub_0209FE30()->w200 & 0xffff) | (sub_0209FE30()->h17e << 16);
        if (sub_020acf44(c) != 0) {
            if (sub_020acf88(c) != sub_020ad24c(sub_0209FE30()->we4)) {
                f = 1;
            } else {
                sub_0209FE30()->a210[idx] = sub_020acf3c(c);
                sub_0209FE30()->a290[idx] = sub_020acf18(c);
                f = 0;
            }
        } else {
            w = sub_0208dd4c();
            if ((w & 0xffff) == 0xa8c0 || ((w & 0xff) == 0xac && (w & 0xff00) >= 0x1000u && (w & 0xff00) <= 0x1f00u) || (w & 0xff) == 0x10) {
                f = 1;
            } else {
                sub_0209FE30()->a210[idx] = sub_020acf88(c);
                sub_0209FE30()->a290[idx] = sub_020acf64(c);
                f = 0;
            }
        }
        if (f != 0) {
            sub_0209FE30()->h17e = sub_0209c01c(0x10000);
            sub_0209FE30()->w19c = b;
        } else {
            s32 err;

            tmp[0] = sub_0208dd4c();
            tmp[1] = sub_020bee10(*sub_0209FE30()->p4);
            err = sub_020a5010(6, sub_0209FE30()->af4[idx], sub_020acf88(c), sub_020acf64(c), tmp, 2);
            sub_0209FE30()->b3cd = 0;
            if (err != 0) {
                return 2;
            }
            sub_0209FE30()->w19c = 0;
        }
        sub_0209FE30()->b194 = 0;
        sub_0209FE30()->b195 = 0;
        sub_0209FE30()->h196 = sub_020acf64(c);
        sub_0209FE30()->w198 = sub_020acf88(c);
    } else {
        sub_0209FE30()->b194 = 1;
        sub_0209FE30()->b195 = 0;
        sub_0209FE30()->h196 = 0;
        sub_0209FE30()->w198 = 0;
        sub_0209FE30()->w19c = b;
        f = 1;
    }
    if (f != 0) {
        ret = sub_020a51d0(&sub_0209FE30()->b194);
    } else {
        sub_0209fed0(0, sub_020bedf8(*sub_0209FE30()->p4), 0, &sub_0209FE30()->b194);
        g = sub_0209FE30();
        g->w18c = 0;
        g->w190 = 0;
    }
    return ret;
}
