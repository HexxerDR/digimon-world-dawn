/* Overlay 2, file 02250650: background picture of the battle screen, made from src\ov02\func_<ADDR>.c:
 * 16 functions 0x02250650-0x02251714. .data 0x0225551C-0x022555D8, .bss 0x0226003C. The record tables and the file names stand in
 * ov02_data_02251714.c. Needs -str noreuse: the ROM holds the folder name ten times, once for each use. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/ov02.h"

typedef struct Src0225079C {
    char *a;
    char *b;
} Src0225079C;
/* Loaded resource block */
typedef struct Res02250BE0 {
    u8 unk0[8];
    u32 unk8;       /* size of the colours at unkC */
    void *unkC;
    s32 unk10;
} Res02250BE0;
/* The state block of this file, one object for all functions */
typedef struct State02250650 {
    u16 unk0;       /* 0x00: frame counter of 022514C4 */
    u8 unk2[6];
    u16 *unk8;
    u16 *unkC;
    Res02250BE0 *unk10;
    Res02250BE0 *unk14;
    Res02250BE0 *unk18;
    Res02250BE0 *unk1C;
    s32 unk20;
    void *unk24;
    void *unk28;
    void *unk2C;
    Res02250BE0 *unk30;
    void *unk34;
    u16 *unk38;
    void *unk3C;
    void *unk40;
    void *unk44;
    Res02250BE0 *unk48;
    void *unk4C;
    u16 *unk50;
} State02250650;
typedef struct ResHdr022514C4 {
    u8 unk0[0x14];
    u16 unk14;
    u8 unk16[2];
    struct {
        u16 time;   /* 0x18: duration, 0xFFFF ends the list */
        u16 start;  /* 0x1A */
        u16 end;    /* 0x1C */
    } frames[1];
} ResHdr022514C4;
/* Entry of the two tables at 0218A90C and 0218A98C (not in a shared header: ov01 uses the block differently) */
typedef struct AnimEntry022514C4 {
    ResHdr022514C4 *hdr;
    void *unk4;
    struct {
        u8 unk0[0x14];
        u8 *unk14;
    } *unk8;
    u16 frame;     /* 0xC */
    u16 last;      /* 0xE */
} AnimEntry022514C4;
extern AnimEntry022514C4 data_ov02_0218A90C[8];
extern AnimEntry022514C4 data_ov02_0218A98C[8];
/* Request for 02049F5C */
typedef struct Params02250BE0 {
    s32 unk0;
    u8 *unk4;
    u8 *unk8;
    s32 unkC;
    s32 unk10;
    Split32 unk14;
} Params02250BE0;
typedef struct Work02250758 {
    u8 unk0[0x10];
    void (*fn)(void);   /* 0x10 */
    u8 unk14[8];
    u16 state;          /* 0x1C */
} Work02250758;
typedef struct Work0225136C {
    u8 unk0[0x1C];
    u16 state;   /* 0x1C */
} Work0225136C;

void func_ov02_02250758(void);
void func_ov02_0225079C(s32 a);
void func_ov02_02250BE0(void);
void func_ov02_02250EDC(void);
void func_ov02_02251100(void);
void func_ov02_0225136C(void);
void func_ov02_022513A4(void);
u16 func_ov02_0225146C(ResHdr022514C4 *res, u16 target);
void func_ov02_022514C4(void);
void func_ov02_022516DC(Split32 x, Split32 y);

/* one entry a picture, 0 = none; defined in ov02_data_02251714.c */
extern const Src0225079C *data_ov02_02256600[76];
extern const Src0225079C *data_ov02_02256730[76];
extern char *const *data_ov02_02256860[76];
extern char *const *data_ov02_02256990[76];

u16 data_ov02_02255540[16] = {0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
                              0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF};
/* Read by nothing. It is in the ROM right in front of this file's .data; it belongs to this file and not to the one in
 * front: the .data of 0224D8F8 is sorted by size (-ipa file), so 12 bytes would stand there between the 8 and the 24, not behind the
 * 64. "ATACK!" is the ROM's spelling. */
char *data_ov02_02255534[3] = {"WAIT..", "ATACK!", "DAMAGE!"};
State02250650 data_ov02_0226003C;

/* 0x02250650 */
void func_ov02_02250650(void) {
    data_ov02_0218A870.unk0.w = 0;
    data_ov02_0218A870.unk8.w = 0;
    data_ov02_0218A870.unk4.w = 0;
    data_ov02_0218A870.unkC.w = 0;
    data_ov02_0218A870.unk10 = 0;
    data_ov02_0218A870.unk14 = 0;
    data_ov02_0218A870.unk12 = 0;
    data_ov02_0218A870.unk16 = 0;
    data_ov02_0218A478 = 1;
}

/* 0x02250690 */
void func_ov02_02250690(void) {
    func_ov02_02250650();
    func_ov02_02250758();
    sub_02081cc4();
    sub_0202eb88(0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
}

/* 0x0225072C */
void func_ov02_0225072C(s32 a, s16 b, s16 c) {
    func_ov02_0225079C(a);
    data_ov02_0218A870.unk0.h.hi = b;
    data_ov02_0218A870.unk8.h.hi = c;
    data_ov02_0218A870.unkC.h.hi = c;
    func_ov02_02250BE0();
}

/* 0x02250758 */
void func_ov02_02250758(void) {
    Work02250758 *work = sub_02082320(func_ov02_0225136C, 0x117);
    data_ov02_0218A870.unk18 = sub_020824b8(work);
    work->fn = func_ov02_02250EDC;
    work->state = 0;
}

/* 0x0225079C */
void func_ov02_0225079C(s32 a) {
    char *const *pa;
    char *const *pb;
    const Src0225079C *pc;
    const Src0225079C *pd;
    AnimEntry022514C4 *p;
    s32 i;
    u16 *w;
    char buf[0x18];

    sub_02082478(data_ov02_0218A870.unk18);
    pa = data_ov02_02256990[a];
    pb = data_ov02_02256860[a];
    pc = data_ov02_02256730[a];
    pd = data_ov02_02256600[a];
    data_ov02_0226003C.unk48 = 0;
    data_ov02_0226003C.unk4C = 0;
    data_ov02_0226003C.unk50 = 0;
    data_ov02_0226003C.unk30 = 0;
    data_ov02_0226003C.unk34 = 0;
    data_ov02_0226003C.unk38 = 0;
    data_ov02_0226003C.unk1C = 0;
    data_ov02_0226003C.unk18 = 0;
    data_ov02_0226003C.unk8 = 0;
    data_ov02_0226003C.unk10 = 0;
    data_ov02_0226003C.unk14 = 0;
    data_ov02_0226003C.unkC = 0;
    data_ov02_0226003C.unk0 = 0;
    if (pa != NULL) {
        if (pa[0] != 0) {
            sub_0207df58(buf, "/dat/btmap/", pa[0]);
            sub_0207de44(&data_ov02_0226003C.unk3C, buf);
            sub_020c7ad0(data_ov02_0226003C.unk3C, &data_ov02_0226003C.unk48);
            data_ov02_0226003C.unk48->unk8 = sub_0207e2e4(data_ov02_0226003C.unk3C, data_ov02_0226003C.unk48);
            data_ov02_0226003C.unk1C = data_ov02_0226003C.unk48;
        }
        if (pa[1] != 0) {
            sub_0207df58(buf, "/dat/btmap/", pa[1]);
            sub_0207de44(&data_ov02_0226003C.unk40, buf);
            sub_020c79b0(data_ov02_0226003C.unk40, &data_ov02_0226003C.unk4C);
            data_ov02_0226003C.unk18 = data_ov02_0226003C.unk4C;
        }
        if (pa[2] != 0) {
            sub_0207df58(buf, "/dat/btmap/", pa[2]);
            sub_0207dd30(&data_ov02_0226003C.unk44, buf);
            sub_020c7b20(data_ov02_0226003C.unk44, &data_ov02_0226003C.unk50);
            data_ov02_0226003C.unk8 = data_ov02_0226003C.unk50;
            w = data_ov02_0226003C.unk8;
            w[0] = (u32)w[0] >> 3;
            w = data_ov02_0226003C.unk8;
            w[1] = (u32)w[1] >> 3;
        }
    }
    if (pc != NULL) {
        p = data_ov02_0218A98C;
        for (i = 0; i < 8; i++, p++) {
            data_ov02_0218A98C[i].hdr = 0;
            data_ov02_0218A98C[i].unk4 = 0;
            data_ov02_0218A98C[i].unk8 = 0;
            data_ov02_0218A98C[i].frame = 0;
            data_ov02_0218A98C[i].last = 0xFFFF;
            if (pc[i].a != 0) {
                sub_0207df58(buf, "/dat/btmap/", pc[i].a);
                sub_0207dd30(&p->hdr, buf);
            }
            if (pc[i].b != 0) {
                sub_0207df58(buf, "/dat/btmap/", pc[i].b);
                sub_0207dd30(&p->unk4, buf);
                sub_020c79b0(data_ov02_0218A98C[i].unk4, &p->unk8);
            }
        }
    }
    if (pb != NULL) {
        if (pb[0] != 0) {
            sub_0207df58(buf, "/dat/btmap/", pb[0]);
            sub_0207de44(&data_ov02_0226003C.unk24, buf);
            sub_020c7ad0(data_ov02_0226003C.unk24, &data_ov02_0226003C.unk30);
            data_ov02_0226003C.unk30->unk8 = sub_0207e2e4(data_ov02_0226003C.unk24, data_ov02_0226003C.unk48);
            data_ov02_0226003C.unk10 = data_ov02_0226003C.unk30;
        }
        if (pb[1] != 0) {
            sub_0207df58(buf, "/dat/btmap/", pb[1]);
            sub_0207de44(&data_ov02_0226003C.unk28, buf);
            sub_020c79b0(data_ov02_0226003C.unk28, &data_ov02_0226003C.unk34);
            data_ov02_0226003C.unk14 = data_ov02_0226003C.unk34;
        }
        if (pb[2] != 0) {
            sub_0207df58(buf, "/dat/btmap/", pb[2]);
            sub_0207dd30(&data_ov02_0226003C.unk2C, buf);
            sub_020c7b20(data_ov02_0226003C.unk2C, &data_ov02_0226003C.unk38);
            data_ov02_0226003C.unkC = data_ov02_0226003C.unk38;
            w = data_ov02_0226003C.unkC;
            w[0] = (u32)w[0] >> 3;
            w = data_ov02_0226003C.unkC;
            w[1] = (u32)w[1] >> 3;
        }
    }
    if (pd != NULL) {
        p = data_ov02_0218A90C;
        for (i = 0; i < 8; i++, p++) {
            data_ov02_0218A90C[i].hdr = 0;
            data_ov02_0218A90C[i].unk4 = 0;
            data_ov02_0218A90C[i].unk8 = 0;
            data_ov02_0218A90C[i].frame = 0;
            data_ov02_0218A90C[i].last = 0xFFFF;
            if (pd[i].a != 0) {
                sub_0207df58(buf, "/dat/btmap/", pd[i].a);
                sub_0207dd30(&p->hdr, buf);
            }
            if (pd[i].b != 0) {
                sub_0207df58(buf, "/dat/btmap/", pd[i].b);
                sub_0207dd30(&p->unk4, buf);
                sub_020c79b0(data_ov02_0218A90C[i].unk4, &p->unk8);
            }
        }
    }
}

/* 0x02250BE0 */
void func_ov02_02250BE0(void) {
    Params02250BE0 p = {0, 0, 0, 0, 0, {0}};
    Res02250BE0 *r;
    u16 *q;
    s32 d;

    r = data_ov02_0226003C.unk18;
    if (r != NULL) {
        sub_0207d958(3, r, 0, r->unk10);
        if (data_ov02_0226003C.unk40 != NULL) {
            sub_0207ee30(data_ov02_0226003C.unk40);
            data_ov02_0226003C.unk40 = NULL;
        }
    }
    r = data_ov02_0226003C.unk14;
    if (r != NULL) {
        sub_0207d958(2, r, 0, r->unk10);
        if (data_ov02_0226003C.unk28 != NULL) {
            sub_0207ee30(data_ov02_0226003C.unk28);
            data_ov02_0226003C.unk28 = NULL;
        }
    }
    r = data_ov02_0226003C.unk1C;
    if (r != NULL) {
        sub_0204cba0(0, r->unk8 >> 1, r->unkC);
        sub_0204cba0(0xF0, 0x10, data_ov02_02255540);
        if (data_ov02_0226003C.unk3C != NULL) {
            sub_0207ee30(data_ov02_0226003C.unk3C);
            data_ov02_0226003C.unk3C = NULL;
        }
    }
    r = data_ov02_0226003C.unk10;
    if (r != NULL) {
        sub_0204cba0(0, r->unk8 >> 1, r->unkC);
        if (data_ov02_0226003C.unk24 != NULL) {
            sub_0207ee30(data_ov02_0226003C.unk24);
            data_ov02_0226003C.unk24 = NULL;
        }
    }
    q = data_ov02_0226003C.unk8;
    if (q != NULL) {
        data_ov02_0218A870.unk10 = q[0];
        data_ov02_0218A870.unk14 = q[1];
        sub_0207d9bc(3, q, 0, 0, data_0218CA0C[0], 0, 0, data_ov02_0218A870.unk10, data_ov02_0218A870.unk14);
        q = data_ov02_0226003C.unk8;
        data_ov02_0218A870.unk10 = q[0];
        data_ov02_0218A870.unk14 = 0x20;
        sub_0207ec20(q + 6, data_0218CA0C[0], 0, 0, data_ov02_0218A870.unk10, data_ov02_0218A870.unk14);
        p.unk4 = data_0218CA0C[0];
        p.unk8 = sub_020025b4();
        p.unk14.h.lo = 0x1000;
        sub_02049f5c(&p);
    }
    q = data_ov02_0226003C.unkC;
    if (q != NULL) {
        data_ov02_0218A870.unk12 = q[0];
        data_ov02_0218A870.unk16 = q[1];
        sub_0207d9bc(2, q, 0, 0, data_0218CA0C[1], 0, 0, data_ov02_0218A870.unk12, data_ov02_0218A870.unk16);
        q = data_ov02_0226003C.unkC;
        data_ov02_0218A870.unk12 = q[0];
        data_ov02_0218A870.unk16 = 0x20;
        d = sub_02028d40(data_ov02_0218A870.unk0.h.hi * 1000, data_ov02_0218A870.unk10 * 8 - 0x100);
        data_ov02_0218A870.unk4.h.hi = (u32)(d * (data_ov02_0218A870.unk12 * 8 - 0x100)) / 1000;
        sub_0207ec20(q + 6, data_0218CA0C[1], 0, 0, data_ov02_0218A870.unk12, data_ov02_0218A870.unk16);
        p.unk4 = data_0218CA0C[1];
        p.unk8 = sub_020026c0();
        p.unk14.h.lo = 0x1000;
        sub_02049f5c(&p);
    }
}

/* free a block and clear its slot (same macro shape as ov07 0x022896C4; the second test is in the ROM) */
#define FREE_SLOT(slot) do { \
    void *h = (slot); \
    if (h != 0) { \
        if (h != 0) sub_020807cc(); \
        sub_020c6d28(g_0218EA0C, h); \
        (slot) = 0; \
    } \
} while (0)
/* 0x02250EDC: free every resource block loaded by 0x0225079C */
void func_ov02_02250EDC(void) {
    s32 i;

    sub_0208245c();
    FREE_SLOT(data_ov02_0226003C.unk3C);
    FREE_SLOT(data_ov02_0226003C.unk40);
    FREE_SLOT(data_ov02_0226003C.unk44);
    FREE_SLOT(data_ov02_0226003C.unk24);
    FREE_SLOT(data_ov02_0226003C.unk28);
    FREE_SLOT(data_ov02_0226003C.unk2C);
    for (i = 0; i < 8; i++) {
        FREE_SLOT(data_ov02_0218A98C[i].unk4);
        FREE_SLOT(data_ov02_0218A98C[i].hdr);
        FREE_SLOT(data_ov02_0218A90C[i].unk4);
        FREE_SLOT(data_ov02_0218A90C[i].hdr);
    }
    func_ov02_02250650();
}

/* 0x02251100 */
void func_ov02_02251100(void) {
    s32 q;
    s16 *x1;
    s16 *y1;
    s16 *x2;
    s16 *y2;
    u8 *b2;
    s16 xv;
    s16 yv;

    sub_02082478(data_ov02_0226003C.unk20);
    sub_0208245c();
    {
    Params02250BE0 p = {0, 0, 0, 0, 0, {0}};
    func_ov02_022514C4();
    data_ov02_0218A870.unkC.h.hi = data_ov02_0218A870.unk8.h.hi;
    q = sub_02028d40(data_ov02_0218A870.unk0.h.hi * 1000, data_ov02_0218A870.unk10 * 8 - 0x100);
    data_ov02_0218A870.unk4.h.hi = (u32)(q * (data_ov02_0218A870.unk12 * 8 - 0x100)) / 1000;
    x1 = &data_ov02_0218A870.unk0.h.hi;
    y1 = &data_ov02_0218A870.unk8.h.hi;
    x2 = &data_ov02_0218A870.unk4.h.hi;
    y2 = &data_ov02_0218A870.unkC.h.hi;
    if (*x1 < 0) {
        *x1 = 0;
    }
    if (*y1 < 0) {
        *y1 = 0;
    }
    if (*x1 > data_ov02_0218A870.unk10 * 8 - 0x100) {
        *x1 = data_ov02_0218A870.unk10 * 8 - 0x100;
    }
    if (*y1 > data_ov02_0218A870.unk14 * 8 - 0xC0) {
        *y1 = data_ov02_0218A870.unk14 * 8 - 0xC0;
    }
    if (*x2 < 0) {
        *x2 = 0;
    }
    if (*y2 < 0) {
        *y2 = 0;
    }
    if (*x2 > data_ov02_0218A870.unk12 * 8 - 0x100) {
        *x2 = data_ov02_0218A870.unk12 * 8 - 0x100;
    }
    if (*y2 > data_ov02_0218A870.unk16 * 8 - 0xC0) {
        *y2 = data_ov02_0218A870.unk16 * 8 - 0xC0;
    }
    if (data_ov02_0226003C.unk8 != NULL) {
        sub_0207ec20(data_ov02_0226003C.unk8 + 6, data_0218CA0C[0], data_ov02_0218A870.unk0.h.hi >> 3,
                      data_ov02_0218A870.unk8.h.hi >> 3, data_ov02_0218A870.unk10, data_ov02_0218A870.unk14);
        p.unk4 = data_0218CA0C[0];
        p.unk8 = sub_020025b4();
        p.unk14.h.lo = 0x1000;
        sub_02049f5c(&p);
    }
    if (data_ov02_0226003C.unkC != NULL) {
        b2 = data_0218CA0C[1];
        sub_0207ec20(data_ov02_0226003C.unkC + 6, b2, data_ov02_0218A870.unk4.h.hi >> 3,
                      data_ov02_0218A870.unkC.h.hi >> 3, data_ov02_0218A870.unk12, data_ov02_0218A870.unk16);
        p.unk4 = b2;
        p.unk8 = sub_020026c0();
        p.unk14.h.lo = 0x1000;
        sub_02049f5c(&p);
    }
    xv = data_ov02_0218A870.unk0.h.hi;
    yv = data_ov02_0218A870.unk8.h.hi;
    sub_0204b62c(3, xv & 7, yv & 7);
    xv = data_ov02_0218A870.unk4.h.hi;
    yv = data_ov02_0218A870.unkC.h.hi;
    sub_0204b62c(2, xv & 7, yv & 7);
    }
}

/* 0x0225136C */
void func_ov02_0225136C(void) {
    Work0225136C *work = sub_0208245c();
    switch (work->state) {
    case 0:
        work->state++;
        break;
    case 1:
        func_ov02_022513A4();
        break;
    }
    func_ov02_02251100();
}

/* 0x022513A4 */
void func_ov02_022513A4(void) {
    u32 x;
    u32 y;
    if (data_ov02_0218A478 == 0) {
        return;
    }
    if (sub_0208113c() == 0) {
        return;
    }
    x = sub_0208118c();
    y = sub_0208119c();
    if (x < 0x78) {
        data_ov02_0218A870.unk0.h.hi -= 2;
    } else if (x > 0x88) {
        data_ov02_0218A870.unk0.h.hi += 2;
    }
    if (y < 0x5A) {
        data_ov02_0218A870.unk8.h.hi -= 2;
    } else if (y > 0x66) {
        data_ov02_0218A870.unk8.h.hi += 2;
    }
}

/* 0x02251444 */
void func_ov02_02251444(void) {
    data_ov02_0218A478 = 0;
}

/* 0x02251458 */
void func_ov02_02251458(void) {
    data_ov02_0218A478 = 1;
}

/* 0x0225146C */
u16 func_ov02_0225146C(ResHdr022514C4 *res, u16 target)
{
    u16 i = 0;
    u16 sum = 0;

    for (;;) {
        u16 v = res->frames[i].time;
        if (v == 0xFFFF) {
            return 0xFFFF;
        }
        sum = sum + v;
        if (target <= sum) {
            return i;
        }
        i++;
    }
}

/* 0x022514C4 */
void func_ov02_022514C4(void) {
    Params02250BE0 p = {0, 0, 0, 0, 0, {0}};
    s32 i;
    s32 n;
    u8 *base;
    u32 f;
    ResHdr022514C4 *hdr;
    ResHdr022514C4 *hdr2;

    i = 0;
    n = data_ov02_0226003C.unk0 >> 1;
    if (n > 0) {
        do {
            hdr = data_ov02_0218A98C[i].hdr;
            if (hdr != NULL) {
                base = data_ov02_0218A98C[i].unk8->unk14;
                f = func_ov02_0225146C(hdr, data_ov02_0218A98C[i].frame);
                if (f == 0xFFFF) {
                    f = 0;
                    data_ov02_0218A98C[i].frame = 0;
                }
                if (f != data_ov02_0218A98C[i].last) {
                    p.unk4 = base + hdr->frames[f].start * 0x20;
                    p.unk8 = (u8 *)sub_0200238c() + hdr->unk14 * 0x20;
                    p.unk14.h.lo = (hdr->frames[f].end - hdr->frames[f].start) * 0x20;
                    sub_02049f5c(&p);
                    data_ov02_0218A98C[i].last = f;
                }
                data_ov02_0218A98C[i].frame++;
            }
            i++;
            n = data_ov02_0226003C.unk0 >> 1;
        } while (i < n);
    }
    i = 0;
    if (n > 0) {
        do {
            hdr2 = data_ov02_0218A90C[i].hdr;
            if (hdr2 != NULL) {
                base = data_ov02_0218A90C[i].unk8->unk14;
                f = func_ov02_0225146C(hdr2, data_ov02_0218A90C[i].frame);
                if (f == 0xFFFF) {
                    f = 0;
                    data_ov02_0218A90C[i].frame = 0;
                }
                if (f != data_ov02_0218A90C[i].last) {
                    p.unk4 = base + hdr2->frames[f].start * 0x20;
                    p.unk8 = (u8 *)sub_02002434() + hdr2->unk14 * 0x20;
                    p.unk14.h.lo = (hdr2->frames[f].end - hdr2->frames[f].start) * 0x20;
                    sub_02049f5c(&p);
                    data_ov02_0218A90C[i].last = f;
                }
                data_ov02_0218A90C[i].frame++;
            }
            i++;
        } while (i < (data_ov02_0226003C.unk0 >> 1));
    }
    if (data_ov02_0226003C.unk0 < 0x10) {
        data_ov02_0226003C.unk0++;
    }
}

/* 0x022516C8 */
void func_ov02_022516C8(s16 a, s16 b) {
    data_ov02_0218A870.unk0.h.hi = a;
    data_ov02_0218A870.unk8.h.hi = b;
}

/* 0x022516DC: struct passed by value (push {r0-r3}); adds a and b into two words of the global block (+0, +8) */
void func_ov02_022516DC(Split32 x, Split32 y) {
    data_ov02_0218A870.unk0.w = data_ov02_0218A870.unk0.w + x.w;
    data_ov02_0218A870.unk8.w = data_ov02_0218A870.unk8.w + y.w;
}
