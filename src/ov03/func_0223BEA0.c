#include "types.h"

/* No usable template (the library template set has no matching threshold chain). Built from the ROM listing. */

extern s32 data_02253AE0;
extern s32 data_02253A7C;
extern u8 data_0224FDE4[];
extern u8 data_02250D44[];
extern u8 data_0224FDF6[];
extern u8 data_0224FDF4[];
extern u8 data_0224FDEC[];

void sub_02233a88(s32, s32 *);
s32 sub_02233a78(void);
s32 sub_0224b334(s32, s32);
s32 sub_022340ac(s32, s32);
void sub_02021b24(void *, s32, void *, s32);
void sub_0224b06c(s32, s32, s32, s32, s32, void *, s32);
s32 sub_0222facc(void);
void sub_0224b034(s32, s32, s32, s32, s32, s32, s32, s32);
void sub_0224af54(s32);

void func_ov03_0223BEA0(void)
{
    s32 v;
    u8 buf[0x10];
    s32 r4;
    s32 x;
    s32 s;
    s32 s2;
    s32 r5;
    s32 r6;
    s32 ret;
    u16 xx;
    u16 yy;

    sub_02233a88(0, &v);
    x = data_02253AE0;

    if (x >= (s32)0xffffb17d) { r4 = 0; goto END; }
    if (x >= (s32)0xffffb17c) { r4 = 2; goto END; }
    if (x >= (s32)0xffffb17b) { r4 = 0x13; goto END; }
    if (x >= (s32)0xffffb175) { r4 = 2; goto END; }
    if (x >= (s32)0xffffb174) { r4 = 0x12; goto END; }
    if (x >= (s32)0xffffb173) { r4 = 2; goto END; }
    if (x >= (s32)0xffffb172) { r4 = 3; goto END; }
    if (x >= (s32)0xffffadf9) { r4 = 2; goto END; }
    if (x >= (s32)0xffffa629) { r4 = 0; goto END; }
    if (x >= (s32)0xffffa241) { r4 = 0x13; goto END; }
    if (x >= (s32)0xffff3cb1) { r4 = 0; goto END; }
    if (x >= (s32)0xffff3cae) { r4 = 7; goto END; }
    if (x >= (s32)0xffff3cad) { r4 = 5; goto END; }
    if (x >= (s32)0xffff3c4e) { r4 = 0; goto END; }
    if (x < (s32)0xffff3c4d) {
        goto blkF;
    }
    r4 = (v == 2) ? 5 : 7;
    goto END;

blkF:
    if (x >= (s32)0xffff3866) { r4 = 0; goto END; }
    if (x < (s32)0xffff3865) {
        goto blkG;
    }
    r4 = (v == 2) ? 5 : 8;
    goto END;

blkG:
    if (x >= (s32)0xffff3862) { r4 = 9; goto END; }
    if (x >= (s32)0xffff3861) { r4 = 5; goto END; }
    if (x >= (s32)0xffff3801) { r4 = 0; goto END; }
    if (x >= (s32)0xffff379d) { r4 = 0x14; goto END; }
    if (x >= (s32)0xffff379a) { r4 = 0x15; goto END; }
    if (x >= (s32)0xffff3799) { r4 = 4; goto END; }
    if (x >= (s32)0xffff34e1) { r4 = 0; goto END; }
    if (x >= (s32)0xffff34de) { r4 = 0xa; goto END; }
    if (x >= (s32)0xffff34dd) { r4 = 0x16; goto END; }
    if (x >= (s32)0xffff347d) { r4 = 0; goto END; }
    if (x >= (s32)0xffff3479) { r4 = 0xb; goto END; }
    if (x >= (s32)0xffff3419) { r4 = 0; goto END; }
    if (x >= (s32)0xffff3415) { r4 = 0xb; goto END; }
    if (x >= (s32)0xffff33b5) { r4 = 0; goto END; }
    if (x >= (s32)0xffff3351) { r4 = 2; goto END; }
    if (x >= (s32)0xffff30f9) { r4 = 0; goto END; }
    r4 = (x >= (s32)0xffff2fcd) ? 2 : 0;

END:
    s = sub_02233a78();
    r5 = sub_0224b334(0, data_0224FDE4[s]);
    r4 = sub_022340ac(data_02253A7C, r4);
    sub_02021b24(buf, 8, data_02250D44, -data_02253AE0);

    yy = *(u16 *)(data_0224FDF6 + (sub_02233a78() << 2));
    xx = *(u16 *)(data_0224FDF4 + (sub_02233a78() << 2));
    sub_0224b06c(r5, xx, yy, 2, 10, buf, 0);

    ret = sub_0222facc();
    sub_0224b034(r5, *(u16 *)(data_0224FDEC + 0), *(u16 *)(data_0224FDEC + 2),
                 *(u16 *)(data_0224FDEC + 4), *(u16 *)(data_0224FDEC + 6), 2, ret, r4);
    sub_0224af54(r5);
}
