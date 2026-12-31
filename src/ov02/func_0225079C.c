#include "types.h"
#include "ov02_b.h"

typedef struct State0225079C {
    u16 unk0;
    u8 unk2[6];
    u16 *unk8;
    u16 *unkC;
    void *unk10;
    void *unk14;
    void *unk18;
    void *unk1C;
    u8 unk20[4];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    struct Buf0225079C *unk30;
    void *unk34;
    u16 *unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    struct Buf0225079C *unk48;
    void *unk4C;
    u16 *unk50;
} State0225079C;

typedef struct Buf0225079C {
    u8 unk0[8];
    s32 unk8;
} Buf0225079C;

typedef struct Ent0225079C {
    s32 a;
    s32 b;
    s32 c;
    u16 d;
    u16 e;
} Ent0225079C;

typedef struct Src0225079C {
    s32 a;
    s32 b;
} Src0225079C;

extern State0225079C data_ov02_0226003C;
extern s32 *data_ov02_02256990[];
extern s32 *data_ov02_02256860[];
extern Src0225079C *data_ov02_02256730[];
extern Src0225079C *data_ov02_02256600[];
extern Ent0225079C data_ov02_0218A98C[8];
extern Ent0225079C data_ov02_0218A90C[8];
extern u8 data_ov02_02255560[];
extern u8 data_ov02_0225556C[];
extern u8 data_ov02_02255578[];
extern u8 data_ov02_02255584[];
extern u8 data_ov02_02255590[];
extern u8 data_ov02_0225559C[];
extern u8 data_ov02_022555A8[];
extern u8 data_ov02_022555B4[];
extern u8 data_ov02_022555C0[];
extern u8 data_ov02_022555CC[];
void func_02082478(s32 a);
void func_0207DF58(void *dst, void *src, s32 n);
void func_0207DE44(void *dst, void *src);
void func_0207DD30(void *dst, void *src);
void func_020C7AD0(s32 a, void *b);
void func_020C79B0(s32 a, void *b);
void func_020C7B20(s32 a, void *b);

void func_ov02_0225079C(s32 a) {
    s32 *pa;
    s32 *pb;
    Src0225079C *pc;
    Src0225079C *pd;
    Ent0225079C *p;
    s32 i;
    u16 *w;
    u8 buf[0x18];

    func_02082478(data_ov02_0218A870.unk18);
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
            func_0207DF58(buf, data_ov02_02255560, pa[0]);
            func_0207DE44(&data_ov02_0226003C.unk3C, buf);
            func_020C7AD0(data_ov02_0226003C.unk3C, &data_ov02_0226003C.unk48);
            data_ov02_0226003C.unk48->unk8 = func_0207E2E4(data_ov02_0226003C.unk3C, data_ov02_0226003C.unk48);
            data_ov02_0226003C.unk1C = data_ov02_0226003C.unk48;
        }
        if (pa[1] != 0) {
            func_0207DF58(buf, data_ov02_0225556C, pa[1]);
            func_0207DE44(&data_ov02_0226003C.unk40, buf);
            func_020C79B0(data_ov02_0226003C.unk40, &data_ov02_0226003C.unk4C);
            data_ov02_0226003C.unk18 = data_ov02_0226003C.unk4C;
        }
        if (pa[2] != 0) {
            func_0207DF58(buf, data_ov02_02255578, pa[2]);
            func_0207DD30(&data_ov02_0226003C.unk44, buf);
            func_020C7B20(data_ov02_0226003C.unk44, &data_ov02_0226003C.unk50);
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
            data_ov02_0218A98C[i].a = 0;
            data_ov02_0218A98C[i].b = 0;
            data_ov02_0218A98C[i].c = 0;
            data_ov02_0218A98C[i].d = 0;
            data_ov02_0218A98C[i].e = 0xFFFF;
            if (pc[i].a != 0) {
                func_0207DF58(buf, data_ov02_02255584, pc[i].a);
                func_0207DD30(&p->a, buf);
            }
            if (pc[i].b != 0) {
                func_0207DF58(buf, data_ov02_02255590, pc[i].b);
                func_0207DD30(&p->b, buf);
                func_020C79B0(data_ov02_0218A98C[i].b, &p->c);
            }
        }
    }
    if (pb != NULL) {
        if (pb[0] != 0) {
            func_0207DF58(buf, data_ov02_0225559C, pb[0]);
            func_0207DE44(&data_ov02_0226003C.unk24, buf);
            func_020C7AD0(data_ov02_0226003C.unk24, &data_ov02_0226003C.unk30);
            data_ov02_0226003C.unk30->unk8 = func_0207E2E4(data_ov02_0226003C.unk24, data_ov02_0226003C.unk48);
            data_ov02_0226003C.unk10 = data_ov02_0226003C.unk30;
        }
        if (pb[1] != 0) {
            func_0207DF58(buf, data_ov02_022555A8, pb[1]);
            func_0207DE44(&data_ov02_0226003C.unk28, buf);
            func_020C79B0(data_ov02_0226003C.unk28, &data_ov02_0226003C.unk34);
            data_ov02_0226003C.unk14 = data_ov02_0226003C.unk34;
        }
        if (pb[2] != 0) {
            func_0207DF58(buf, data_ov02_022555B4, pb[2]);
            func_0207DD30(&data_ov02_0226003C.unk2C, buf);
            func_020C7B20(data_ov02_0226003C.unk2C, &data_ov02_0226003C.unk38);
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
            data_ov02_0218A90C[i].a = 0;
            data_ov02_0218A90C[i].b = 0;
            data_ov02_0218A90C[i].c = 0;
            data_ov02_0218A90C[i].d = 0;
            data_ov02_0218A90C[i].e = 0xFFFF;
            if (pd[i].a != 0) {
                func_0207DF58(buf, data_ov02_022555C0, pd[i].a);
                func_0207DD30(&p->a, buf);
            }
            if (pd[i].b != 0) {
                func_0207DF58(buf, data_ov02_022555CC, pd[i].b);
                func_0207DD30(&p->b, buf);
                func_020C79B0(data_ov02_0218A90C[i].b, &p->c);
            }
        }
    }
}
