#include "types.h"

typedef struct {
    s32 type;
    s32 value;
} Cond0228E438;

typedef struct {
    s32 prev;                   /* 0x00: species it evolves from */
    s32 next[3];                /* 0x04 */
    Cond0228E438 own[3];        /* 0x10 */
    Cond0228E438 evolve[3][3];  /* 0x28 */
} Evolution0228E438;

typedef struct {
    s32 w0;
    s32 species;
} Mon0228E438;

typedef struct {
    u8 pad0[0x2c];
    Mon0228E438 *mon;       /* 0x2c */
    u8 pad30[8];
    s32 target;             /* 0x38 */
    u8 pad3c[0x1d];
    u8 forward;             /* 0x59 */
} Obj0228E438;

extern s32 sub_02030714(s32 species);
extern s32 sub_020307fc(s32 rank);
extern Evolution0228E438 *sub_02032db8(s32 species);
extern s32 sub_0203d68c(s16 msg, u16 *a, u16 *b, u16 *c);
extern u16 *sub_0204a05c(s32 size);
extern void sub_0203d86c(s32 value, s32 digits, u16 *buf, s32 flag);
extern u16 *sub_0203d528(s16 id);
extern u16 *sub_0203d720(s16 id);

/* is this the species the screen asks about? */
static inline BOOL IsTarget(const Obj0228E438 *o, const s32 species)
{
    return species == o->target;
}

s32 func_ov07_0228E438(Obj0228E438 *o, s32 n)
{
    s32 i;
    s32 species;
    s32 rank = sub_020307fc(sub_02030714(o->target));
    Evolution0228E438 *evo;
    Cond0228E438 *cond;
    u16 *buf;

    if (rank >= sub_020307fc(sub_02030714(o->mon->species))) {
        species = sub_02032db8(o->target)->prev;
    } else {
        species = o->mon->species;
        for (i = 0; i < 5; i++) {
            evo = sub_02032db8(species);
            if (IsTarget(o, evo->prev)) {
                break;
            }
            species = evo->prev;
        }
        if (i == 5) {
            species = sub_02032db8(o->target)->prev;
        }
    }

    evo = sub_02032db8(species);
    cond = 0;
    for (i = 0; i < 3; i++) {
        if (o->target == evo->next[i]) {
            cond = &evo->evolve[i][n];
            o->forward = 1;
            break;
        }
    }
    if (evo->prev == o->target) {
        cond = &evo->own[n];
        o->forward = 0;
    }
    if (cond == 0) {
        return 0;
    }

    switch (cond->type) {
    case 0:
        return sub_0203d68c(cond->type, 0, 0, 0);
    case 1:
        buf = sub_0204a05c(6);
        sub_0203d86c(cond->value, 2, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 2:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 3:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 4:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 5:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 6:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 7:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 8:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 9:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 10:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 11:
        buf = sub_0204a05c(8);
        sub_0203d86c(cond->value, 3, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 12:
        buf = sub_0204a05c(8);
        sub_0203d86c(cond->value, 3, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 14:
        buf = sub_0204a05c(8);
        sub_0203d86c(cond->value, 3, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 15:
        buf = sub_0204a05c(8);
        sub_0203d86c(cond->value, 3, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 16:
    case 17:
        buf = sub_0204a05c(8);
        sub_0203d86c(cond->value, 3, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 18:
    case 19:
        buf = sub_0204a05c(8);
        sub_0203d86c(cond->value, 3, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 20:
        return sub_0203d68c(cond->type, sub_0203d528(cond->value), 0, 0);
    case 21:
        return sub_0203d68c(cond->type, sub_0203d720(cond->value), 0, 0);
    case 22:
        return sub_0203d68c(cond->type, sub_0203d720(cond->value), 0, 0);
    case 23:
        return 0;
    case 24:
        buf = sub_0204a05c(6);
        sub_0203d86c(cond->value, 2, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 13:
        buf = sub_0204a05c(8);
        sub_0203d86c(cond->value, 3, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    }
    return 0;
}


