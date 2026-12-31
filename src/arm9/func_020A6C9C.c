#include "types.h"

typedef unsigned long long u64;

#pragma pack(4)
typedef struct {
    u8 pad0[4];
    u32 *p4;
    u8 pad8[5];
    u8 b0d;
    u8 pad0e[2];
    u32 *p10;
    u8 pad14;
    u8 b15;
    u8 b16;
    u8 pad17[0x24 - 0x17];
    s32 f24;
    u8 pad28[0xa4 - 0x28];
    u16 h0a4;
    u8 padA6[0xe4 - 0xa6];
    s32 f0e4;
    s32 f0e8;
    u64 t0ec;
    u32 f0f4[0x184 - 0xf4 >> 2];
    u64 t184;
    u64 t18c;
    u8 x194[0xc];
    s32 f1a0;
    u8 pad1a4[6];
    u8 b1aa;
    u8 pad1ab[2];
    u8 b1ad;
    u8 b1ae;
    u8 pad1af[0x1bc - 0x1af];
    s32 f1bc;
    u64 t1c0;
    u32 f1c8;
    u64 t1cc;
    u8 pad1d4[0x1f0 - 0x1d4];
    u64 t1f0;
    u64 t1f8;
    u8 pad200[4];
    s32 f204;
    u8 pad208[0x3cc - 0x208];
    u8 b3cc;
    u8 b3cd;
    u16 h3ce;
    s32 f3d0;
    u8 x3d4[0x454 - 0x3d4];
    s32 f454;
    s32 f458;
    u64 t45c;
    u8 pad464[0x47c - 0x464];
    void (*f47c)(s32);
    s32 f480;
} DwcCtl;
#pragma pack()

extern DwcCtl *func_arm9_0209FE30(void);
extern s32 sub_0209b888(void);
extern void sub_020abbb4(u32 *);
extern void sub_020bf0c8(u32);
extern u64 sub_02006490(void);
extern void sub_020a653c(s32, s32);
extern void sub_020a37c4(u32, s32);
extern s32 sub_020a3978(void);
extern s32 sub_020a33d0(s32);
extern void sub_020a55e8(s32);
extern s32 sub_020a1034(void);
extern s32 sub_020a3094(u32);
extern void sub_020a6600(void);
extern void sub_020a5010(s32, s32, s32, u32, void *, s32);
extern s32 sub_020a3160(u32);
extern void sub_020a2440(void);
extern s32 sub_0209cfe0(void);
extern void sub_0209fed0(s32, s32, s32, void *);
extern void sub_020ad2b8(s32);
extern void sub_020a7650(u32 *);
extern void sub_020c1f0c(void);
extern s32 sub_020a2380(void);
extern s32 sub_020a1e10(void);
extern s32 sub_020a1950(void);
extern void sub_020a113c(void);
extern void sub_020a5d60(void);

#define G func_arm9_0209FE30
#define ELAPSED(t) ((((sub_02006490() - (t)) << 6)) / 0x82ea)

void func_arm9_020A6C9C(s32 arg)
{
    u32 r5;

    if (G() == 0) {
        return;
    }
    if (sub_0209b888() != 0) {
        return;
    }
    if (arg == 0) {
        if (G()->p10 != 0) {
            sub_020abbb4(G()->p10);
        }
        if (G()->p4 == 0) {
            return;
        }
        sub_020bf0c8(*G()->p4);
        return;
    }
    if (G()->f1a0 == 0) {
        return;
    }
    switch (G()->f1a0) {
    case 4:
        if (G()->f1c8 != 0) {
            if (ELAPSED(G()->t1cc) > G()->f1c8) {
                G()->f1c8 = 0;
                if (G()->b15 == 3) {
                    G()->b1aa += 1;
                    if (G()->b1aa > 5) {
                        sub_020a653c(6, -0x13a2e);
                        return;
                    }
                    sub_020a37c4(G()->f0f4[0], 0);
                    if (sub_020a3978() != 0) {
                        return;
                    }
                } else {
                    if (sub_020a33d0(0) == 0) {
                        return;
                    }
                }
            }
        }
        if (G()->f1bc == 0) {
            break;
        }
        r5 = G()->b0d * 3000 + 3000;
        if (ELAPSED(G()->t1c0) < r5) {
            break;
        }
        sub_020a37c4(G()->f0f4[0], 0);
        if (sub_020a3978() == 0) {
            break;
        }
        return;
    case 2:
    case 3:
    case 5:
        if (G()->f0e8 <= 0) {
            break;
        }
        if (G()->f1a0 == 3) {
            r5 = G()->b0d * 3000 + 3000;
        } else {
            r5 = (G()->f0e8 == 1) ? 1000 : 3000;
        }
        if (ELAPSED(G()->t0ec) <= r5) {
            break;
        }
        sub_020a55e8(G()->f204);
        if (sub_020a1034() != 0) {
            return;
        }
        G()->f0e8 = 0;
        break;
    case 7:
        if (G()->t18c != 0) {
            if (ELAPSED(G()->t18c) <= 25000) {
                break;
            }
            G()->t18c = 0;
            if (sub_020a3094(G()->f0f4[0]) != 0) {
                break;
            }
            return;
        }
        if (G()->b3cc != 6) {
            break;
        }
        if (ELAPSED(G()->t45c) <= 6000) {
            break;
        }
        G()->b3cd += 1;
        if (G()->b3cd > 5) {
            sub_020a6600();
            if (sub_020a3094(G()->f0f4[0]) != 0) {
                break;
            }
            return;
        }
        sub_020a5010(6, G()->f454, G()->f3d0, G()->h3ce, G()->x3d4, G()->f458);
        if (sub_020a3978() == 0) {
            break;
        }
        return;
    case 11:
        if (G()->b3cc != 2) {
            break;
        }
        if ((G()->b15 == 0 && ELAPSED(G()->t45c) > 6000) || (G()->b15 != 0 && ELAPSED(G()->t45c) > 19000)) {
            sub_020a6600();
            if (sub_020a3160(G()->f0f4[G()->b0d + 1]) != 0) {
                break;
            }
            return;
        }
        break;
    case 13:
        if (G()->b3cc != 8) {
            break;
        }
        if (ELAPSED(G()->t45c) <= 30000) {
            break;
        }
        G()->b3cd += 1;
        if (G()->b3cd != 0) {
            sub_020a6600();
            if (G()->b15 == 2) {
                if (sub_020a3160(G()->f0f4[G()->b0d]) != 0) {
                    break;
                }
                return;
            }
            sub_020a2440();
        } else {
            sub_020a5010(8, G()->f454, G()->f3d0, G()->h3ce, G()->x3d4, G()->f458);
            if (sub_020a3978() == 0) {
                break;
            }
            return;
        }
        break;
    case 1:
        if (sub_0209cfe0() != 5) {
            break;
        }
        if (ELAPSED(G()->t1f8) <= 30000) {
            break;
        }
        if (G()->b1ad >= 5) {
            if (sub_020a3094(G()->f0f4[0]) != 0) {
                break;
            }
            return;
        } else {
            sub_020a5010(0x40, G()->f0f4[0], G()->f24, G()->h0a4, 0, 0);
            if (sub_020a3978() != 0) {
                return;
            }
            G()->b1ad += 1;
            G()->t1f8 = sub_02006490() - 12567750;
        }
        break;
    }

    if (G()->f1a0 == 0xb || G()->f1a0 == 6) {
        if (G()->t184 != 0) {
            if (ELAPSED(G()->t184) > 10000) {
                sub_0209fed0(1, 0, 0, G()->x194);
            }
        }
    }
    if (G()->f0e4 != 0) {
        sub_020ad2b8(G()->f0e4);
    }
    sub_020a7650(G()->p10);
    sub_020c1f0c();
    if (G()->p4 != 0) {
        sub_020bf0c8(*G()->p4);
    }
    if (G()->f1a0 == 0x12) {
        if (ELAPSED(G()->t1f0) > 3000) {
            if (sub_020a2380() != 0) {
                return;
            }
        }
    }
    if (sub_020a1e10() == 0) {
        return;
    }
    if (sub_020a1950() == 0) {
        return;
    }
    sub_020a113c();
    if (G()->b1ae == 0) {
        return;
    }
    if (G()->f1a0 != 0xa) {
        return;
    }
    G()->b16 = G()->b0d;
    sub_020a5d60();
    G()->b1ae = 0;
    if (G()->f47c == 0) {
        return;
    }
    G()->f47c(G()->f480);
}
