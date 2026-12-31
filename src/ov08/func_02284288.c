#include "types.h"


typedef struct {
    u8 b[15];
} B02284288;

typedef struct {
    u16 k;
    s16 v;
} G02284288;

typedef struct {
    u8 pad0[0x1a];
    u8 b1a;
    u8 pad1b[0x3c - 0x1b];
    s32 w3c;
    s32 w40;
    s16 h44;
    s16 h46;
    s16 h48;
    s16 h4a;
    s16 h4c;
    s16 h4e;
    u8 pad50[2];
    s16 h52;
    u8 pad54[0x76 - 0x54];
    s16 h76;
    u8 pad78[0x9c - 0x78];
    s32 w9c;
    u8 padA0[0x108 - 0xa0];
    s16 h108;
    s16 h10a;
    s16 h10c;
    s16 h10e;
    s16 h110;
    s16 h112;
    s16 h114;
    s16 h116;
} O02284288;

extern G02284288 g_ov08_02296D60[4] __attribute__((aligned(4)));
extern s32 sub_02082090(u16);
extern s32 sub_02055810(O02284288 *, s16);
extern s32 sub_02283de0(O02284288 *);

void func_ov08_02284288(O02284288 *a, O02284288 *b)
{
    u8 T[15] = {0, 30, 30, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20};
    u8 W[16];
    s32 L1[15] = {3, 4, 1, 2, 5, 6, 7, 8, 9, 10, 14, 13, 12, 11, -1};
    s32 L2[15] = {3, 4, 1, 2, 5, 6, 11, 12, 13, 14, 10, 9, 8, 7, -1};
    u8 flag;
    u8 cnt;
    s32 i;
    s16 la;
    s16 lb;
    s32 d;
    u8 r;
    s32 lvl;

    if (sub_02082090(100) < 10) {
        if (a->h52 < 99 && a->h52 == a->h76) {
            a->w9c = sub_02055810(a, a->h76);
        }
        if (a->h52 < 99) {
            a->h52++;
        }
    }
    flag = 0;
    if (sub_02283de0(a) == sub_02283de0(b)) {
        flag++;
    }
    {
        u32 k;
        u8 *q;
        u8 *p;
        p = W;
        q = T;
        k = 7;
        do {
            u8 c0 = q[0], c1 = q[1];
            q += 2;
            p[0] = c0;
            p[1] = c1;
            p += 2;
        } while (--k);
        p[0] = q[0];
    }
    switch (b->b1a) {
    case 0:
        W[7] += 30;
        W[5] += 20;
        W[2] += 20;
        if (flag == 0) {
            W[11] -= 10;
            W[12] -= 10;
            W[13] -= 10;
            W[14] -= 10;
            W[7] -= 15;
            W[3] -= 10;
            W[5] -= 10;
        }
        break;
    case 2:
        W[8] += 30;
        W[3] += 20;
        W[1] += 20;
        if (flag == 0) {
            W[11] -= 10;
            W[12] -= 10;
            W[13] -= 10;
            W[14] -= 10;
            W[8] -= 15;
            W[3] -= 10;
            W[6] -= 10;
        }
        break;
    case 6:
        W[9] += 30;
        W[2] += 20;
        W[4] += 20;
        if (flag == 0) {
            W[11] -= 10;
            W[12] -= 10;
            W[13] -= 10;
            W[14] -= 10;
            W[9] -= 15;
            W[1] -= 15;
            W[4] -= 10;
        }
        break;
    case 4:
        W[10] += 30;
        W[6] += 20;
        W[5] += 20;
        if (flag == 0) {
            W[11] -= 10;
            W[12] -= 10;
            W[13] -= 10;
            W[14] -= 10;
            W[10] -= 15;
            W[1] -= 15;
            W[2] -= 15;
        }
        break;
    case 1:
        W[11] += 30;
        W[3] += 20;
        W[5] += 20;
        if (flag == 0) {
            W[7] -= 10;
            W[8] -= 10;
            W[9] -= 10;
            W[10] -= 10;
            W[11] -= 15;
            W[2] -= 15;
            W[5] -= 10;
        }
        break;
    case 5:
        W[13] += 30;
        W[1] += 20;
        W[4] += 20;
        if (flag == 0) {
            W[7] -= 10;
            W[8] -= 10;
            W[9] -= 10;
            W[10] -= 10;
            W[13] -= 15;
            W[2] -= 15;
            W[4] -= 15;
        }
        break;
    case 7:
        W[14] += 30;
        W[1] += 20;
        W[2] += 20;
        if (flag == 0) {
            W[7] -= 10;
            W[8] -= 10;
            W[9] -= 10;
            W[10] -= 10;
            W[14] -= 15;
            W[6] -= 10;
            W[5] -= 10;
        }
        break;
    case 3:
        W[12] += 30;
        W[3] += 20;
        W[6] += 20;
        if (flag == 0) {
            W[7] -= 10;
            W[8] -= 10;
            W[9] -= 10;
            W[10] -= 10;
            W[12] -= 15;
            W[3] -= 10;
            W[1] -= 15;
        }
        break;
    }
    cnt = 0;
    __clear(g_ov08_02296D60, sizeof(g_ov08_02296D60));
    if (sub_02283de0(a) == 0) {
        i = 0;
        for (;;) {
            if (L1[i] == -1) {
                break;
            }
            if (sub_02082090(100) < W[L1[i]]) {
                g_ov08_02296D60[cnt++].k = L1[i];
                if (cnt >= 3) {
                    break;
                }
            }
            i++;
        }
    } else {
        i = 0;
        for (;;) {
            if (L2[i] == -1) {
                break;
            }
            if (sub_02082090(100) < W[L2[i]]) {
                g_ov08_02296D60[cnt++].k = L2[i];
                if (cnt >= 3) {
                    break;
                }
            }
            i++;
        }
    }
    {
    u8 P[5];
    P[0] = 10;
    P[1] = 50;
    P[2] = 20;
    P[3] = 15;
    P[4] = 5;
    la = a->h76 + 100;
    lb = b->h76 + 100;
    d = la - lb;
    if (d >= 10) {
        P[0] -= 10;
        P[1] -= 10;
        P[3] += 15;
        P[4] += 5;
    } else if (d < 10 && d > 0) {
        P[0] -= 10;
        P[1] -= 5;
        P[3] += 10;
        P[4] += 5;
    } else if (d == 0) {
        P[0] += 5;
        P[4] -= 5;
    } else if (d < 0 && d >= -5) {
        P[2] += 5;
        P[3] -= 5;
    } else if (d < -5 && d > -10) {
        P[1] += 10;
        P[3] -= 10;
    } else {
        P[0] += 5;
        P[1] += 10;
        P[3] -= 10;
        P[4] -= 5;
    }
    for (i = 0; i < cnt; i++) {
        r = sub_02082090(100);
        if (r < P[0]) {
            lvl = 0;
        } else if (r < P[0] + P[1]) {
            lvl = 1;
        } else if (r < P[0] + P[1] + P[2]) {
            lvl = 2;
        } else if (r < P[0] + P[1] + P[2] + P[3]) {
            lvl = 3;
        } else {
            lvl = 4;
        }
        switch (g_ov08_02296D60[i].k) {
        case 0:
            break;
        case 1:
        case 2:
            if (lvl == 0) {
                g_ov08_02296D60[i].v = 120;
            } else if (lvl == 1) {
                g_ov08_02296D60[i].v = 70;
            } else if (lvl == 2) {
                g_ov08_02296D60[i].v = 20;
            } else if (lvl == 3) {
                g_ov08_02296D60[i].v = -10;
            } else if (lvl == 4) {
                g_ov08_02296D60[i].v = -30;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            if (lvl == 0) {
                g_ov08_02296D60[i].v = 12;
            } else if (lvl == 1) {
                g_ov08_02296D60[i].v = 7;
            } else if (lvl == 2) {
                g_ov08_02296D60[i].v = 2;
            } else if (lvl == 3) {
                g_ov08_02296D60[i].v = -1;
            } else if (lvl == 4) {
                g_ov08_02296D60[i].v = -3;
            }
            break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            if (lvl == 0) {
                g_ov08_02296D60[i].v = 8;
            } else if (lvl == 1) {
                g_ov08_02296D60[i].v = 4;
            } else if (lvl == 2) {
                g_ov08_02296D60[i].v = 2;
            } else if (lvl == 3) {
                g_ov08_02296D60[i].v = -1;
            } else if (lvl == 4) {
                g_ov08_02296D60[i].v = -3;
            }
            break;
        }
        switch (g_ov08_02296D60[i].k) {
        case 0:
            break;
        case 1:
            a->w40 += g_ov08_02296D60[i].v;
            if (a->w40 > 9999) {
                a->w40 = 9999;
            }
            if (a->w40 < 1) {
                a->w40 = 1;
            }
            a->w3c = a->w40;
            break;
        case 2:
            a->h46 += g_ov08_02296D60[i].v;
            if (a->h46 > 9999) {
                a->h46 = 9999;
            }
            if (a->h46 < 1) {
                a->h46 = 1;
            }
            a->h44 = a->h46;
            break;
        case 3:
            a->h48 += g_ov08_02296D60[i].v;
            if (a->h48 > 999) {
                a->h48 = 999;
            }
            if (a->h48 < 1) {
                a->h48 = 1;
            }
            break;
        case 4:
            a->h4a += g_ov08_02296D60[i].v;
            if (a->h4a > 999) {
                a->h4a = 999;
            }
            if (a->h4a < 1) {
                a->h4a = 1;
            }
            break;
        case 5:
            a->h4c += g_ov08_02296D60[i].v;
            if (a->h4c > 999) {
                a->h4c = 999;
            }
            if (a->h4c < 1) {
                a->h4c = 1;
            }
            break;
        case 6:
            a->h4e += g_ov08_02296D60[i].v;
            if (a->h4e > 999) {
                a->h4e = 999;
            }
            if (a->h4e < 1) {
                a->h4e = 1;
            }
            break;
        case 7:
            a->h108 += g_ov08_02296D60[i].v;
            if (a->h108 > 1400) {
                a->h108 = 1400;
            }
            if (a->h108 < -500) {
                a->h108 = -500;
            }
            break;
        case 8:
            a->h10c += g_ov08_02296D60[i].v;
            if (a->h10c > 1400) {
                a->h10c = 1400;
            }
            if (a->h10c < -500) {
                a->h10c = -500;
            }
            break;
        case 9:
            a->h114 += g_ov08_02296D60[i].v;
            if (a->h114 > 1400) {
                a->h114 = 1400;
            }
            if (a->h114 < -500) {
                a->h114 = -500;
            }
            break;
        case 10:
            a->h110 += g_ov08_02296D60[i].v;
            if (a->h110 > 1400) {
                a->h110 = 1400;
            }
            if (a->h110 < -500) {
                a->h110 = -500;
            }
            break;
        case 11:
            a->h10a += g_ov08_02296D60[i].v;
            if (a->h10a > 1400) {
                a->h10a = 1400;
            }
            if (a->h10a < -500) {
                a->h10a = -500;
            }
            break;
        case 12:
            a->h10e += g_ov08_02296D60[i].v;
            if (a->h10e > 1400) {
                a->h10e = 1400;
            }
            if (a->h10e < -500) {
                a->h10e = -500;
            }
            break;
        case 13:
            a->h112 += g_ov08_02296D60[i].v;
            if (a->h112 > 1400) {
                a->h112 = 1400;
            }
            if (a->h112 < -500) {
                a->h112 = -500;
            }
            break;
        case 14:
            a->h116 += g_ov08_02296D60[i].v;
            if (a->h116 > 1400) {
                a->h116 = 1400;
            }
            if (a->h116 < -500) {
                a->h116 = -500;
            }
            break;
        }
    }
}
}
