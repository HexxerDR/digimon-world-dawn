#include "types.h"
#include "ov08_x.h"

/* Digimon selection screen state machine (no confirmation menu); compare func_ov08_02288448. */

typedef struct Ctx0228AA34 {
    u8 unk0[0x7C];
    s32 result;  /* 0x7C */
    s32 unk80;   /* 0x80 */
    u8 unk84[0xC4 - 0x84];
    u16 timer;   /* 0xC4 */
    u8 unkC6[0xD7 - 0xC6];
    u8 state;    /* 0xD7 */
} Ctx0228AA34;

typedef struct ListParams0228AA34 {
    s32 unk0;
    s32 unk4;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    s32 unk10;
} ListParams0228AA34;

typedef struct Global0228AA34 {
    u8 unk0[3];
    u8 unk3;
    u8 unk4[0x30];
    Ov08Ent164 *shown; /* 0x34 */
    s32 unk38;         /* 0x38 */
    u8 unk3C[4];
    s32 answer;        /* 0x40 */
    u8 unk44[0x74 - 0x44];
    ListParams0228AA34 params; /* 0x74 */
} Global0228AA34;

#define GLOBAL (*(Global0228AA34 *)&g_02296D70)

extern u8 g_0228BF28[];

extern void sub_0202a610(s32);
extern void sub_02286d40(Ctx0228AA34 *, s32);
extern void sub_0228baa4(void);
extern void sub_022857b4(Ctx0228AA34 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void *sub_0203d714(void *, s32);
extern void sub_022859f4(Ctx0228AA34 *, s32, s32, s32, s32, s32, s32, void *);
extern void sub_0228653c(void);
extern void sub_02286564(Ctx0228AA34 *, Ov08Ent164 *);
extern void sub_0228745c(s32, s32, s32);
extern void sub_02285fc4(s32);
extern void sub_02285f18(void);
extern void sub_020e8fec(ListParams0228AA34, s32, s32, s32);
extern Ov08Ent164 *sub_020e9400(void);
extern void sub_02286630(Ov08Ent164 *);
extern void sub_02285d98(void);
extern void sub_02285ab4(Ctx0228AA34 *, s32, s32, s32, s32, s32, s32);
extern s32 sub_020e9320(void);
extern s32 sub_0228bc0c(Ov08Ent164 *);
extern void sub_020e92e4(void);
extern void sub_02286548(void);
extern void sub_02285f64(void);
extern void sub_0228597c(Ctx0228AA34 *, s32);
extern void sub_02287528(s32, s32, s32);
extern s32 sub_020e9304(void);
extern void sub_0228ba68(void);

s32 func_ov08_0228AA34(Ctx0228AA34 *c)
{
    Ov08Ent164 *ent;

    if (c->state == 0) {
        sub_0202a610(2);
        sub_02286d40(c, 1);
        sub_0228baa4();
        sub_022857b4(c, 0, 0, 0x64, 0, 0, 0, 0, 0x20, 6, 0x28, 5);
        sub_022859f4(c, 0, 2, 1, 0x14, 0, 0x80, sub_0203d714(g_0228BF28, 4));
        sub_022857b4(c, 0, 1, 0x62, 0, 6, 0, 0, 0xf, 0x10, 0x70, 6);
        sub_0228653c();
        sub_02286564(c, g_02135A50);
        sub_0228745c(0, 2, 0);
        sub_0228745c(1, 2, 0);
        c->timer = 0x20;
        c->state++;
        GLOBAL.shown = 0;
    } else if (c->state == 1) {
        if (c->timer != 0) {
            c->timer--;
            return 0;
        }
        sub_02285fc4(1);
        sub_02285f18();
        GLOBAL.params.unk0 = 1;
        GLOBAL.params.unk4 = 0;
        GLOBAL.params.unk8 = 0;
        GLOBAL.params.unkA = 0;
        GLOBAL.params.unkC = 0;
        GLOBAL.params.unkE = 0;
        GLOBAL.params.unk10 = 0;
        sub_020e8fec(GLOBAL.params, 4, 5, 0);
        GLOBAL.unk38 = 1;
        GLOBAL.unk3 = 1;
        c->state++;
    } else if (c->state == 2) {
        if (c->timer == 0) {
            ent = sub_020e9400();
            if (GLOBAL.shown != ent && *(s32 *)&ent->b[4] != -1) {
                sub_02286630(ent);
                sub_02285d98();
                GLOBAL.unk3 = 1;
                sub_02285ab4(c, *(s32 *)&ent->b[4], -1, 0xc0, 0xa8, 0, 0);
                GLOBAL.shown = ent;
            }
            GLOBAL.answer = sub_020e9320();
            if (GLOBAL.answer == 1) {
                c->result = sub_0228bc0c(ent);
                c->state = 5;
            } else if (GLOBAL.answer == 2) {
                c->unk80 = -1;
                c->state = 3;
            }
        }
    } else if (c->state == 3) {
        sub_020e92e4();
        sub_02286548();
        sub_02285d98();
        sub_02285f64();
        sub_0228597c(c, 1);
        sub_0228597c(c, 0);
        sub_02287528(0, 2, 0);
        sub_02287528(1, 2, 0);
        c->timer = 0x20;
        c->state = 4;
    } else if (c->state == 4) {
        if (c->timer != 0) {
            c->timer--;
            return 0;
        }
        if (sub_020e9304()) {
            sub_0228ba68();
            sub_02286d40(c, 0);
            sub_0202a610(1);
            return 0xff;
        }
    } else if (c->state == 5) {
        sub_020e92e4();
        sub_02286548();
        sub_02285d98();
        sub_02285f64();
        sub_0228597c(c, 1);
        sub_0228597c(c, 0);
        sub_02287528(0, 2, 0);
        sub_02287528(1, 2, 0);
        c->timer = 0x20;
        c->state = 6;
    } else if (c->state == 6) {
        if (c->timer != 0) {
            c->timer--;
            return 0;
        }
        if (sub_020e9304()) {
            sub_02286d40(c, 0);
            sub_0202a610(1);
            return 1;
        }
    }
    return 0;
}
