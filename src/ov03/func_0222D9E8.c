#include "types.h"

/* Thumb. Builds a pair of 6-byte ids (the constant one with bit 1 cleared, and the console's), stores them
   ordered in p, and logs both when the debug flag is set. Name in the ROM listing only. */
typedef struct Mac_0222D9E8 {
    u8 b[6];
} Mac_0222D9E8;

typedef struct Ip_0222D9E8 {
    u8 b[4];
} Ip_0222D9E8;

typedef struct Pair_0222D9E8 {
    Mac_0222D9E8 first;   /* 0x00 */
    Mac_0222D9E8 second;  /* 0x06 */
    Ip_0222D9E8 ip;       /* 0x0c */
} Pair_0222D9E8;

extern Ip_0222D9E8 data_02250414;
extern Mac_0222D9E8 data_0225253C;
extern Mac_0222D9E8 data_02252534;
extern s32 data_02250350;

void func_0222DB04(Mac_0222D9E8 *x);
void func_0222B51C(char *a, Mac_0222D9E8 *b);
s32 sub_0201a1c0(const void *a, const void *b, u32 n);

static inline void CopyIp_0222D9E8(Ip_0222D9E8 *dst, const Ip_0222D9E8 *src)
{
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

static inline void CopyMac_0222D9E8(Mac_0222D9E8 *dst, const Mac_0222D9E8 *src)
{
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
}

s32 func_ov03_0222D9E8(Pair_0222D9E8 *p)
{
    Mac_0222D9E8 buf;
    Mac_0222D9E8 tmp;
    char big1[0x20];
    char big2[0x20];

    CopyIp_0222D9E8(&p->ip, &data_02250414);
    CopyMac_0222D9E8(&buf, &data_0225253C);
    buf.b[0] &= 0xFD;
    func_0222DB04(&tmp);
    CopyMac_0222D9E8(&data_02252534, &tmp);
    if (sub_0201a1c0(&buf, &tmp, 6) <= 0) {
        CopyMac_0222D9E8(&p->first, &tmp);
        CopyMac_0222D9E8(&p->second, &buf);
    } else {
        CopyMac_0222D9E8(&p->first, &buf);
        CopyMac_0222D9E8(&p->second, &tmp);
    }
    if (data_02250350 != 0) {
        func_0222B51C(big1, &tmp);
        func_0222B51C(big2, &buf);
    }
    return 1;
}