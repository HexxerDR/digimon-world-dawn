#include "types.h"
#include "ov02_b.h"

/* File-local view of the battle BG resource block (same as BgRes in ov02_a.h). */
typedef struct ResHdr02247338 {
    u16 w;
    u16 h;
    u8 unk4[8];
    void *unkC;
} ResHdr02247338;

typedef struct BgRes02247338 {
    s32 res[3];                  /* 0x000 */
    ResHdr02247338 *out[3];      /* 0x00C */
    u8 colors[0x200];            /* 0x018 */
    u16 unk218;                  /* 0x218 */
    u16 unk21A;
} BgRes02247338;

typedef struct Bat02247338 {
    u8 unk0[0x88C];
    BgRes02247338 bg[9];         /* 0x088C */
    u8 unk1B88[0x4E94 - 0x1B88];
    TextObj objs[56];            /* 0x4E94 */
    u8 unk5754[0x74C1 - 0x5754];
    u8 unk74C1;                  /* 0x74C1 */
    u8 unk74C2[4];
    u8 unk74C6;                  /* 0x74C6 */
    u8 unk74C7;                  /* 0x74C7 */
    u8 unk74C8;                  /* 0x74C8 */
    u8 unk74C9;
    u16 unk74CA;                 /* 0x74CA */
    u16 unk74CC;                 /* 0x74CC */
} Bat02247338;

#define GB ((Bat02247338 *)g_Battle)

typedef struct Work02247338 {
    u8 unk0[0x1C];
    u8 state;      /* 0x1C */
    u8 substate;   /* 0x1D */
    u8 unk1E[0x2A - 0x1E];
    u8 unk2A;      /* 0x2A */
    u8 unk2B[0x2F - 0x2B];
    u8 unk2F;      /* 0x2F */
    u8 unk30[0x48 - 0x30];
    s32 timer;     /* 0x48 */
} Work02247338;

typedef struct Tmpl02247338 {
    s16 x;
    s16 y;
    u8 unk4[0x28];
} Tmpl02247338;

typedef struct Pos02254B40 {
    u8 unk0[0xFC];
    Tmpl02247338 t[11];
} Pos02254B40;

extern Pos02254B40 data_ov02_02254B40;
extern u16 data_02135A00[];

typedef struct Unk02247338 {
    s8 unk0;
    s8 unk1;
} Unk02247338;

s32 func_ov02_0222CB8C(void *src, TextObj *dst);
void func_ov02_02228CD0(s32 id, BgRes02247338 *res);
void func_02049E24(s32 a, s32 b, s32 c, s32 d);
void func_02058B9C(u16 a, s16 b, s16 c, u16 d, s32 e, s32 f);
void func_02059024(s32 id, u8 b);
void func_0204EDBC(s32 a, s32 b, s32 c);
void func_0204EF08(s32 a, s32 b, s32 c);
void func_0203D354(s32 a);
void func_0203D86C(s32 value, s32 digits, u16 *out, s32 d);
void func_0204F2BC(s32 a);
s32 sub_02054030(s32);
s32 func_020D9B30(void);
s32 func_arm9_020338C4(s32);
void *func_0205B340(void);
void func_02052A0C_v(TextObj *t, void *a, s32 b, s32 c);
void *func_0203D40C_v(s32 id);
void sub_020d2ee8(s32, s32, s32);
void sub_020d2f58(void);
s32 func_0202BF7C(u16 a);
s32 sub_0202cbc4(void);
u16 func_0204A32C_l(s32 a, s32 b, ResHdr02247338 *res);
u32 func_0207E2E4_l(s32 res, ResHdr02247338 *hdr);
void func_0204CBA0_l(s32 a, u32 b, void *pal);

void func_ov02_02247338(Work02247338 *w)
{
    s32 n;
    Battle *b;
    BgRes02247338 *bg;
    TextObj *o;
    Tmpl02247338 *q;
    s32 i;
    s32 j;
    u32 t;
    u16 buf[10];
    WindowParams p;

    switch (w->substate) {
    case 0:
        func_0204CD5C(0, 0x100, 0x7FFF, 0, 1);
        func_0204CD5C(0x900, 0x100, 0x7FFF, 0, 1);
        func_0204CD5C(0xA00, 0x800, 0x7FFF, 0, 1);
        func_0204CDB4(0, 0x100, 0x7FFF, 0, 1);
        func_0204CDB4(0x900, 0x100, 0x7FFF, 0, 1);
        func_0204CDB4(0xA00, 0x800, 0x7FFF, 0, 1);
        GB->unk74C7 = 0;
        GB->unk74C6 = 0;
        w->timer = 60;
        w->substate++;
        return;
    case 1: {
        BattleLayer *layer;
        if (w->timer > 0) {
            w->timer--;
            return;
        }
        func_0204BECC(0x1C);
        layer = &g_Battle->layers[0];
        func_ov02_02228D14(layer);
        func_0204B934(1, layer->unk218);
        layer = &g_Battle->layers[1];
        func_ov02_02228D14(layer);
        func_0204B934(0, layer->unk218);
        layer = &g_Battle->layers[2];
        func_ov02_02228D14(layer);
        func_0204B934(1, layer->unk218);
        layer = &g_Battle->layers[3];
        func_ov02_02228D14(layer);
        func_0204B934(1, layer->unk218);
        layer = &g_Battle->layers[7];
        func_ov02_02228D14(layer);
        func_0204B934(1, layer->unk218);
        func_0204B99C(2, g_Battle->layers[8].unk218);
        func_ov02_0222B0F0();
        func_021FD070(0);
        func_021FD070(0x40);
        func_021FD194();
        func_020823E8(data_ov02_0218A870.unk18);
        for (i = 0; i < 0x100; i++) {
            if (func_02058E64(i) != NULL) {
                func_02058DCC(i);
            }
        }
        func_ov02_0222E09C();
        for (i = 4; i >= 0; i--) {
            func_ov02_0222E108(i);
        }
        for (i = 0; i < 8; i++) {
            func_02059E38(((Unk02247338 *)func_02059764(i))->unk1);
        }
        func_ov02_0222D4D8();
        func_0204F2B0(2);
        func_0204F2B0(3);
        func_0204F2B0(4);
        w->substate++;
        return;
    }
    case 2:
        func_02049D94(0, 1, 2, 3);
        func_02049E24(0, 1, 2, 3);
        func_0204E82C(0, 1);
        sub_020d2ee8(GB->unk74C8 == 0 ? 2 : 3, 0xE, 0xD);
        b = g_Battle;
        bg = &((Bat02247338 *)b)->bg[0];
        func_ov02_02228CD0(0xBF, bg);
        bg->unk218 = func_0204A32C_l(2, -1, bg->out[1]);
        t = func_0207E2E4_l(((Bat02247338 *)b)->bg[0].res[0], bg->out[0]);
        func_0204CBA0_l(0xB0, t >> 1, bg->out[0]->unkC);
        p.unk0 = 2;
        p.unk2 = bg->unk218;
        p.unk4 = 0xB;
        p.x = p.y = p.unkA = p.unkC = 0;
        p.w = 0x20;
        p.h = 0x18;
        p.data = &bg->out[2]->unkC;
        p.unk18 = 0x40;
        p.unk1A = 0x20;
        func_0204A3A4(&p);
        func_02058B9C(0x21D, 0x28, 0xA8, 0xE, 0, 0);
        func_02058F10(0);
        func_02059024(0, 1);
        func_0204B62C(0, 0, 0);
        func_0204B62C(1, 0, 0);
        func_0204B62C(2, 0, 0);
        func_0204B62C(3, 0, 0);
        func_0204EDBC(0, 2, 0xC);
        func_0204EDBC(6, 3, 0xD);
        func_0204EF08(0, 4, 0xB);
        func_0204EF08(6, 5, 0xC);
        func_0203D354(0);
        if (GB->unk74C8 == 1) {
            n = 0xF;
        } else {
            n = sub_02054030(0) * 20 + 50 - sub_02054030(1) * 10;
        }
        if (func_020D9B30() == 0) {
            n *= 2;
        }
        func_arm9_020338C4(n);

        o = &GB->objs[0];
        func_ov02_0222CB8C(&data_ov02_02254B40.t[0], o);
        func_02051330(o);
        func_02052A0C_v(o, func_0203D40C_v(0x3C), 0, 0x270F);
        func_02052474(data_ov02_02254B40.t[0].x, data_ov02_02254B40.t[0].y, o);

        o = &GB->objs[1];
        q = &data_ov02_02254B40.t[1];
        func_ov02_0222CB8C(q, o);
        func_02051330(o);
        if (GB->unk74C8 == 0) {
            func_02052A0C_v(o, data_02135A00, 0, 0x270F);
        } else {
            func_02052A0C_v(o, func_0205B340(), 0, 0x270F);
        }
        func_02052474(q->x, q->y, o);

        o = &GB->objs[2];
        q = &data_ov02_02254B40.t[2];
        func_ov02_0222CB8C(q, o);
        func_02051330(o);
        func_02052A0C_v(o, func_0203D40C_v(0x3D), 0, 0x270F);
        func_02052474(q->x, q->y, o);

        o = &GB->objs[3];
        q = &data_ov02_02254B40.t[3];
        func_ov02_0222CB8C(q, o);
        func_02051330(o);
        if (GB->unk74C8 == 1) {
            func_02052A0C_v(o, data_02135A00, 0, 0x270F);
        } else {
            func_02052A0C_v(o, func_0205B340(), 0, 0x270F);
        }
        func_02052474(q->x, q->y, o);

        o = &GB->objs[4];
        q = &data_ov02_02254B40.t[4];
        func_ov02_0222CB8C(q, o);
        func_02051330(o);
        func_02052A0C_v(o, func_0203D40C_v(0x3A), 0, 0x270F);
        func_02052474(q->x, q->y, o);

        o = &GB->objs[5];
        q = &data_ov02_02254B40.t[5];
        func_ov02_0222CB8C(q, o);
        func_02051330(o);
        buf[0] = 0x17;
        func_0203D86C(n, 4, &buf[1], 0);
        for (i = 0; i < 4; i++) {
            if (buf[i + 1] != 0) {
                j = 0;
                while (1) {
                    buf[j + 1] = buf[i + 1];
                    if (buf[i + 1] == 0xFFFF) {
                        goto done;
                    }
                    i++;
                    j++;
                }
            }
        }
    done:
        func_02052A0C_v(o, buf, 0, 0x270F);
        func_02052474(q->x, q->y, o);

        o = &GB->objs[6];
        q = &data_ov02_02254B40.t[6];
        func_ov02_0222CB8C(q, o);
        func_02051330(o);
        func_02052A0C_v(o, func_0203D40C_v(0x3B), 0, 0x270F);
        func_02052474(q->x, q->y, o);

        o = &GB->objs[7];
        q = &data_ov02_02254B40.t[7];
        func_ov02_0222CB8C(q, o);
        func_02051330(o);
        func_02052A0C_v(o, func_0203D40C_v(0x3C), 0, 0x270F);
        func_02052474(q->x, q->y, o);

        o = &GB->objs[8];
        q = &data_ov02_02254B40.t[8];
        func_ov02_0222CB8C(q, o);
        func_02051330(o);
        func_0203D86C(GB->unk74CA, 3, buf, 0);
        func_02052A0C_v(o, buf, 0, 0x270F);
        func_02052474(q->x, q->y, o);

        o = &GB->objs[9];
        q = &data_ov02_02254B40.t[9];
        func_ov02_0222CB8C(q, o);
        func_02051330(o);
        func_02052A0C_v(o, func_0203D40C_v(0x3D), 0, 0x270F);
        func_02052474(q->x, q->y, o);

        o = &GB->objs[10];
        q = &data_ov02_02254B40.t[10];
        func_ov02_0222CB8C(q, o);
        func_02051330(o);
        func_0203D86C(GB->unk74CC, 3, buf, 0);
        func_02052A0C_v(o, buf, 0, 0x270F);
        func_02052474(q->x, q->y, o);

        func_0204CCA4(0, 0x100, 0x7FFF, 0, 1);
        func_0204CCA4(0x900, 0x100, 0x7FFF, 0, 1);
        func_0204CCA4(0xA00, 0x800, 0x7FFF, 0, 1);
        func_0204CD00(0, 0x100, 0x7FFF, 0, 1);
        func_0204CD00(0x900, 0x100, 0x7FFF, 0, 1);
        func_0204CD00(0xA00, 0x800, 0x7FFF, 0, 1);
        w->timer = 60;
        w->substate++;
        return;
    case 3:
        if (w->timer > 0) {
            w->timer--;
            return;
        }
        w->substate++;
    case 4:
        w->unk2A = 5;
        w->substate++;
        return;
    case 5:
        if (func_020D9A90() == 1) {
            return;
        }
        w->substate++;
    case 6:
        if (w->unk2F == 0) {
            return;
        }
        func_02058EB8(0);
        w->substate++;
        return;
    case 7:
        if (!(func_02080ABC() & 0x201) && func_0202BF7C(0) != 1) {
            return;
        }
        func_0204BFA4(1);
        func_0202C1A8(0xBA, 1, -1, 8, 0xF, 4);
        w->substate++;
        return;
    case 8:
        switch (sub_0202cbc4()) {
        case 0:
            func_0202CC2C(0xBB, -1, 2);
            GB->unk74C6 = 1;
            w->unk2A = 3;
            w->substate++;
            return;
        case 1:
        case 0x270F:
            func_0202CC2C(0xBB, -1, 2);
            GB->unk74C6 = 2;
            w->unk2A = 3;
            w->substate++;
            return;
        }
        return;
    case 9: {
        Bat02247338 *bb = GB;
        if (bb->unk74C7 == 0) {
            return;
        }
        if (bb->unk74C7 == 1 && bb->unk74C6 == 1) {
            bb->unk74C1 = 1;
            func_0202CC2C(0xBC, -1, 2);
        } else {
            bb->unk74C1 = 0;
            func_0202CC2C(0xBD, -1, 2);
        }
        w->timer = 0xB4;
        w->substate++;
        return;
    }
    case 10:
        if (w->timer > 0) {
            w->timer--;
            return;
        }
        func_0202CB34();
        w->timer = 30;
        w->substate++;
        return;
    case 11:
        if (w->timer > 0) {
            w->timer--;
            return;
        }
        func_0204CD5C(0, 0x100, 0, 0, 1);
        func_0204CD5C(0x900, 0x100, 0, 0, 1);
        func_0204CD5C(0xA00, 0x800, 0, 0, 1);
        func_0204CDB4(0, 0x100, 0, 0, 1);
        func_0204CDB4(0x900, 0x100, 0, 0, 1);
        func_0204CDB4(0xA00, 0x800, 0, 0, 1);
        w->timer = 60;
        w->substate++;
        return;
    case 12: {
        BattleLayer *layer;
        if (w->timer == 2) {
            sub_020d2f58();
        }
        if (w->timer > 0) {
            w->timer--;
            return;
        }
        func_0205B38C();
        for (i = 0; i < 0x100; i++) {
            if (func_02058E64(i) != NULL) {
                func_02058DCC(i);
            }
        }
        func_0207AC0C();
        func_0207AC30();
        layer = &g_Battle->layers[0];
        func_ov02_02228D14(layer);
        func_0204B934(2, layer->unk218);
        for (i = 0; i < 0x38; i++) {
            func_02051BC4(&g_Battle->unk4E94[i]);
        }
        func_0204F2B0(1);
        func_0204F2B0(2);
        func_0204F2B0(3);
        func_0204F2BC(4);
        func_0204F2BC(5);
        func_0203D3DC();
        func_0204D030(-1);
        func_0204F4DC();
        w->state = 0x12;
        return;
    }
    case 13:
        w->substate = 0xE;
        return;
    case 14:
        func_0202CB34();
        func_0204CD5C(0, 0x100, 0, 0, 1);
        func_0204CD5C(0x900, 0x100, 0, 0, 1);
        func_0204CD5C(0xA00, 0x800, 0, 0, 1);
        func_0204CDB4(0, 0x100, 0, 0, 1);
        func_0204CDB4(0x900, 0x100, 0, 0, 1);
        func_0204CDB4(0xA00, 0x800, 0, 0, 1);
        w->timer = 60;
        w->substate = 0xC;
        return;
    }
}
