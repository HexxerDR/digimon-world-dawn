#include "types.h"

unsigned long sub_02080abc(void);
unsigned long sub_02080aec(void);
void sub_022a5a24(u8 *, long);
void sub_020cc7e0(u16, long);
void sub_020cc7b4(u16, u16);
long sub_02055d70(void *, long);
void sub_022a8a1c(u8 *, u16, long);
void sub_022a8b24(u8 *, long);
void sub_0204bfa4(long);
void sub_022a8c44(u8 *, long, long);
void sub_020cc81c(u16, s16, s16);
void sub_022a9334(u8 *, long);
void sub_022a93c0(u8 *, long);
void sub_022a905c(u8 *, long);
unsigned long sub_0203d714(u8 *, long);
void sub_0202d068(long, long, long, long, long, long, long);
long sub_0202de1c(void);
long sub_0202cb34(void);

typedef struct {
    unsigned long w0;
    u16 h4;
    u16 h6;
    unsigned long w8;
    unsigned long w12;
    unsigned long w16;
} Ent14;

extern u8 data_022AB2B8[];
extern u8 data_022AB2F0[];
extern Ent14 data_022ABA08[] __attribute__((aligned(4)));
extern Ent14 data_022ABA6C[] __attribute__((aligned(4)));
extern u8 data_022AA55C[];
extern u8 data_021393DC[];

unsigned long sub_0208119c(void);
void sub_020cdea4(void);
long sub_020cdda0(u8 *, unsigned long);
void sub_020cde3c(unsigned long);

long func_ov13_022A94B4(u8 *p)
{
    long row;
    u8 a0;
    u8 b0;
    u8 c0;
    unsigned long f1;
    unsigned long f2;
    long v;
    unsigned long key;
    unsigned long lim;
    unsigned long x;
    u16 pos;
    int i;
    long v1;
    long v2;
    long v3;
    Ent14 ta;
    Ent14 tb;

    f1 = sub_02080abc();
    f2 = sub_02080aec();
    a0 = p[0x90];
    b0 = p[0x91];
    c0 = p[0xa6];

    switch (*(u16 *)(p + 0x62)) {
    case 0:
        sub_022a5a24(p, 4);
        sub_020cc7e0(5, 1);
        sub_020cc7b4(5, 0);
        *(u16 *)(p + 0x62) = 1;
        break;

    case 1:
        v = sub_02055d70(data_022AB2B8, 7);
        row = 0xff;
        if ((v & 0xff00) != 0xff00) {
            row = (v >> 8) & 0xff;
            switch (row) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                if ((unsigned long)row <= (u8)(p[0xa4] - 1)) {
                    p[0x90] = row;
                    row = 5;
                } else {
                    row = 0xff;
                }
                break;
            case 5:
            case 6:
                break;
            }
        } else {
            key = v & 0xff;
            if (key != 0xff) {
                if (key < p[0xa4]) {
                    row = 0xfe;
                    if (p[0x90] != key) {
                        p[0x90] = key;
                    }
                }
            } else if (sub_02080abc() & 1) {
                if (p[0x90] < p[0xa4]) {
                    row = 5;
                } else {
                    row = 6;
                }
            } else if (sub_02080abc() & 2) {
                row = 6;
            }
        }
        if (row == 5) {
            sub_020cc7b4(0, 1);
            sub_020cc7b4(1, 3);
            sub_020cc7e0(2, 1);
            sub_020cc7e0(3, 1);
            sub_020cc7b4(2, 0);
            sub_020cc7b4(3, 2);
            sub_020cc7e0(5, 0);
            *(u16 *)(p + 0x62) = 2;
            sub_022a5a24(p, 5);
            sub_022a8a1c(p, data_022ABA6C[p[0x91] + p[0xa6]].h4, 1);
            sub_022a8b24(p, 1);
            sub_0204bfa4(1);
        } else if (row == 6) {
            *(u16 *)(p + 0x62) = 5;
        } else if (f2 & 0x40) {
            if (--p[0x90] == 0xff) {
                if (f1 & 0x40) {
                    p[0x90] = p[0xa4];
                } else {
                    p[0x90] = 0;
                }
            }
        } else if (f2 & 0x80) {
            p[0x90]++;
            if (p[0x90] > p[0xa4]) {
                if (f1 & 0x80) {
                    p[0x90] = 0;
                } else {
                    p[0x90] = p[0xa4];
                }
            }
        }
        if (p[0x90] != a0 || p[0x91] != b0 || p[0xa6] != c0) {
            sub_0204bfa4(0);
            sub_022a8c44(p, data_022ABA08[p[0x90]].h4, 0);
        }
        if (p[0x90] < p[0xa4]) {
            sub_020cc7b4(5, 0);
            sub_020cc7e0(0, 1);
            sub_020cc7e0(1, 1);
            sub_020cc81c(0, 0x10, (p[0x90] << 4) + 0x30);
            sub_020cc81c(1, 0x70, (p[0x90] << 4) + 0x30);
        } else {
            sub_020cc7b4(5, 1);
            sub_020cc7e0(0, 0);
            sub_020cc7e0(1, 0);
        }
        break;

    case 2:
        if (sub_02055d70(data_022AB2F0, 8) == 0xffff) {
            *(u16 *)(p + 0x62) = 3;
        }
        break;

    case 3:
        v = sub_02055d70(data_022AB2F0, 8);
        lim = p[0xa5];
        if (lim > 6) {
            lim = 6;
        }
        row = 0xff;
        if ((v & 0xff00) != 0xff00) {
            row = (v >> 8) & 0xff;
            switch (row) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                p[0x91] = row;
                row = 6;
                break;
            case 6:
                row = 6;
                break;
            case 7:
                row = 0xff;
                break;
            }
        } else {
            key = v & 0xff;
            if (key != 0xff) {
                row = key;
                if ((long)key < (long)lim) {
                    if (p[0x91] != key) {
                        p[0x91] = key;
                        sub_0204bfa4(0);
                    }
                } else if (key == 7) {
                    x = sub_0208119c();
                    if (x >= 0x30 && x <= 0x94) {
                        pos = x - 0x30;
                        p[0xa6] = pos / (100 / (p[0xa7] + 1));
                        if (p[0xa6] > p[0xa7]) {
                            p[0xa6] = p[0xa7];
                        }
                    }
                    row = 0xfe;
                } else {
                    row = 0xfe;
                }
            } else if (sub_02080abc() & 1) {
                row = 6;
            } else if (sub_02080abc() & 2) {
                row = 7;
            }
        }
        if (row == 6) {
            *(u16 *)(p + 0x62) = 4;
            sub_0204bfa4(1);
        } else if (row == 7) {
            sub_020cc7e0(2, 0);
            sub_020cc7e0(3, 0);
            sub_020cc7b4(0, 0);
            sub_020cc7b4(1, 2);
            *(u16 *)(p + 0x62) = 0;
            sub_022a9334(p, 1);
            sub_022a93c0(p, 1);
            sub_022a8c44(p, data_022ABA08[p[0x90]].h4, 0);
            sub_022a5a24(p, 4);
            sub_0204bfa4(3);
            return 0;
        } else if ((f2 & 0x20) && row == 0xff) {
            if (p[0xa6] > 6) {
                p[0xa6] -= 6;
            } else {
                p[0xa6] = 0;
                p[0x91] = 0;
            }
        } else if (f2 & 0x10) {
            if (p[0xa6] <= p[0xa7] - 6) {
                p[0xa6] += 6;
            } else {
                p[0xa6] = p[0xa7];
                p[0x91] = 5;
            }
        } else if (f2 & 0x40) {
            if (p[0x91] == 0) {
                if (p[0xa6] == 0) {
                    if (f1 & 0x40) {
                        p[0x91] = 5;
                        p[0xa6] = p[0xa7];
                    }
                } else {
                    p[0xa6]--;
                    p[0x91] = 0;
                }
            } else {
                p[0x91]--;
            }
        } else if (f2 & 0x80) {
            if (p[0x91] >= 5) {
                if (p[0xa6] >= p[0xa7]) {
                    if (f1 & 0x80) {
                        p[0x91] = 0;
                        p[0xa6] = 0;
                    }
                } else {
                    p[0x91] = 5;
                    p[0xa6]++;
                }
            } else {
                p[0x91]++;
            }
        }
        if (p[0x90] != a0 || p[0x91] != b0 || p[0xa6] != c0) {
            sub_0204bfa4(0);
            sub_022a8c44(p, data_022ABA6C[p[0x91] + p[0xa6]].h4, 1);
            sub_022a905c(p, 1);
        }
        sub_020cc81c(2, 0x88, (p[0x91] << 4) + 0x30);
        sub_020cc81c(3, 0xe8, (p[0x91] << 4) + 0x30);
        break;

    case 4:
        ta = data_022ABA08[a0];
        tb = data_022ABA6C[p[0x91] + p[0xa6]];
        data_022ABA08[p[0x90]] = tb;
        data_022ABA6C[p[0x91] + p[0xa6]] = ta;
        sub_022a9334(p, 1);
        sub_022a93c0(p, 1);
        sub_022a905c(p, 0);
        sub_022a8c44(p, data_022ABA08[p[0x90]].h4, 0);
        sub_020cc7e0(0, 1);
        sub_020cc7e0(1, 1);
        sub_020cc7e0(2, 0);
        sub_020cc7e0(3, 0);
        sub_020cc7b4(0, 0);
        sub_020cc7b4(1, 2);
        *(u16 *)(p + 0x62) = 0;
        break;

    case 5:
        sub_020cc7b4(5, 0);
        sub_020cc7e0(0, 0);
        sub_020cc7e0(1, 0);
        sub_020cc7e0(2, 0);
        sub_020cc7e0(3, 0);
        v1 = sub_0203d714(data_022AA55C, 0x22);
        v2 = sub_0203d714(data_022AA55C, 0x17);
        v3 = sub_0203d714(data_022AA55C, 0x18);
        sub_0202d068(3, v1, v2, v3, 0xb, 0xc, 0xf);
        *(u16 *)(p + 0x62) = 6;
        break;

    case 6:
        v = sub_0202de1c();
        if (v == -1) {
            break;
        }
        switch (v) {
        case 0:
            sub_0202cb34();
            for (i = 0; i < 5; i++) {
                if (data_022ABA08[i].w0 != 0) {
                    sub_020cdea4();
                }
            }
            for (i = 0; i < 0x32; i++) {
                if (sub_020cdda0(data_021393DC, data_022ABA6C[i].w0) == 0) {
                    sub_020cde3c(data_022ABA6C[i].h4);
                }
            }
            return 1;
        case 1:
            sub_0202cb34();
            *(u16 *)(p + 0x62) = 0;
            break;
        }
        break;
    }
    return 0;
}




