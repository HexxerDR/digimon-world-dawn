#include "types.h"

typedef struct Fix02059940 {
    u16 frac;
    s16 px;
} Fix02059940;

typedef struct Pos02059940 {
    Fix02059940 x;
    Fix02059940 y;
} Pos02059940;

typedef struct Gauge02059940 {
    u8 pad0[8];
    s32 value;          /* 0x08 */
    s32 unkC;           /* 0x0C */
    s32 max;            /* 0x10 */
    u8 pad14[4];
    s16 x;              /* 0x18 */
    s16 y;              /* 0x1A */
    u8 pad1C[0xA4 - 0x1C];
} Gauge02059940;

typedef struct Text02059940 {
    u8 pad0[0x28];
} Text02059940;

/* sprites of one battle unit */
typedef struct UnitView02059940 {
    u8 flags;           /* 0x000 */
    s8 unit;            /* 0x001 */
    s16 state;          /* 0x002 */
    u8 size;            /* 0x004: 1-5 */
    u8 sprFrame;        /* 0x005 */
    u8 sprType;         /* 0x006 */
    u8 sprIcon;         /* 0x007 */
    u8 pad8[0x54];
    Text02059940 level; /* 0x05C */
    Gauge02059940 hp;   /* 0x084 */
    Gauge02059940 mp;   /* 0x128 */
    u8 pad1CC[4];
    Pos02059940 pos;    /* 0x1D0 */
    Pos02059940 unk1D8; /* 0x1D8 */
    Pos02059940 posHp;  /* 0x1E0 */
    Pos02059940 unk1E8; /* 0x1E8 */
    Pos02059940 posMp;  /* 0x1F0 */
    Pos02059940 posType; /* 0x1F8 */
    Pos02059940 posIcon; /* 0x200 */
    Pos02059940 posLevel; /* 0x208 */
    u8 pad210[0x10];
} UnitView02059940;     /* 0x220 */

typedef struct Unit02059940 {
    u8 pad0[2];
    s16 hp;             /* 0x02 */
    s16 shownHp;        /* 0x04 */
    s16 maxHp;          /* 0x06 */
    u8 pad8[2];
    s16 shownMp;        /* 0x0A */
    s16 maxMp;          /* 0x0C */
    u8 padE[2];
    u8 ailment;         /* 0x10 */
    u8 pad11;
    u8 level;           /* 0x12 */
    u8 pad13;
    s32 uid;            /* 0x14 */
    u8 pad18[0x10];
} Unit02059940;         /* 0x28 */

typedef struct Mon02059940 {
    s32 uid;            /* 0x00 */
    s32 species;        /* 0x04 */
    u8 pad8[0x12];
    u8 type;            /* 0x1A */
} Mon02059940;

typedef struct Enemy02059940 {
    u16 species;        /* 0x00 */
    u8 pad2;
    u8 type;            /* 0x03 */
} Enemy02059940;

extern UnitView02059940 g_arm9_0216FD60[] __attribute__((aligned(4)));
extern Unit02059940 g_arm9_0216FB80[];

s32 sub_0205a3f8(s32 unit);
void sub_02058dcc(s32 spr);
Mon02059940 *sub_02032ae4(s32 uid);
u16 sub_020306ec(s32 species);
u32 sub_0205487c(void);
s32 sub_02055ca0(s32 uid);
Enemy02059940 *sub_02032c38(s32 uid);
Mon02059940 *sub_02053e6c(s32 uid);
void sub_02059888(UnitView02059940 *view, s32 x, s32 y);
void sub_02058b9c(u16 res, s16 x, s16 y, u16 pal, u16 a, s32 spr);
void sub_02058eb8(u8 spr);
void sub_020597b8(UnitView02059940 *view, s32 anim);
void sub_0205353c(Gauge02059940 *gauge);
void sub_020590cc(s32 spr, u16 anim);
void sub_0203d86c(s32 value, s32 digits, u16 *dst, s32 a);
void sub_02052e94(Text02059940 *text, u16 *str);
void sub_02052648(Text02059940 *text, s32 x, s32 y);

/* the five offset blocks are also in 0x02059E9C */
static inline void SetHpPos(UnitView02059940 *view)
{
    s32 dy;
    s32 dx;

    if (view->size == 1) {
        dx = 0x10;
        dy = -0x10;
    } else if (view->size == 2) {
        dx = 0x10;
        dy = -0x10;
    } else {
        dx = 0x10;
        dy = -0x10;
    }
    view->posHp.x.px = view->pos.x.px + dx;
    view->posHp.y.px = view->pos.y.px + dy;
}

static inline void SetMpPos(UnitView02059940 *view)
{
    s32 dy;
    s32 dx;

    if (view->size == 1) {
        dx = 0x10;
        dy = -8;
    } else if (view->size == 2) {
        dx = 0;
        dy = 0;
    } else {
        dx = 0;
        dy = 0;
    }
    view->posMp.x.px = view->pos.x.px + dx;
    view->posMp.y.px = view->pos.y.px + dy;
}

static inline void SetTypePos(UnitView02059940 *view)
{
    s32 dy;
    s32 dx;

    if (view->size == 1) {
        dx = 0;
        dy = -0x18;
    } else if (view->size == 2) {
        dx = 0x10;
        dy = -0x18;
    } else if (view->size == 3) {
        dx = 0x28;
        dy = -0x18;
    } else if (view->size == 4) {
        dx = 0x40;
        dy = -0x18;
    } else {
        dx = 0x58;
        dy = -0x18;
    }
    view->posType.x.px = view->pos.x.px + dx;
    view->posType.y.px = view->pos.y.px + dy;
}

static inline void SetIconPos(UnitView02059940 *view)
{
    s32 dy;
    s32 dx;

    if (view->size == 1) {
        dx = 0x10;
        dy = -0x30;
    } else if (view->size == 2) {
        dx = 0x20;
        dy = -0x30;
    } else if (view->size == 3) {
        dx = 0x38;
        dy = -0x30;
    } else if (view->size == 4) {
        dx = 0x50;
        dy = -0x30;
    } else {
        dx = 0x68;
        dy = -0x30;
    }
    view->posIcon.x.px = view->pos.x.px + dx;
    view->posIcon.y.px = view->pos.y.px + dy;
}

static inline void SetLevelPos(UnitView02059940 *view)
{
    s32 dy;
    s32 dx;

    if (view->size == 1) {
        dx = 6;
        dy = -0x18;
    } else if (view->size == 2) {
        dx = 0x16;
        dy = -0x18;
    } else if (view->size == 3) {
        dx = 0x2e;
        dy = -0x18;
    } else if (view->size == 4) {
        dx = 0x46;
        dy = -0x18;
    } else {
        dx = 0x5e;
        dy = -0x18;
    }
    view->posLevel.x.px = view->pos.x.px + dx;
    view->posLevel.y.px = view->pos.y.px + dy;
}

void func_arm9_02059940(s32 unit, s32 x, s32 y)
{
    s32 anim;
    s32 size;
    s32 frame;
    Unit02059940 *info;
    UnitView02059940 *view;
    s32 idx;
    u8 type;
    s32 slot;
    u8 enemy;
    u16 icon;
    u16 str[10];

    idx = sub_0205a3f8(unit);
    view = &g_arm9_0216FD60[idx];
    info = &g_arm9_0216FB80[view->unit];
    slot = idx + 5;
    view->state = 0;
    g_arm9_0216FD60[idx].flags = 0;
    view->sprFrame = slot;
    if (view->sprFrame != 0xff) {
        sub_02058dcc(view->sprFrame);
    }

    if (view->unit <= 5) {
        Mon02059940 *mon;

        frame = 0x30;
        mon = sub_02032ae4(info->uid);
        icon = sub_020306ec(mon->species);
        type = mon->type;
        size = 1;
        anim = 4;
        enemy = 0;
    } else if (!(sub_0205487c() & 0x40)) {
        Enemy02059940 *foe;

        size = sub_02055ca0(info->uid);
        if (size == 2) {
            frame = 0x34;
            anim = 10;
        } else if (size == 3) {
            frame = 0x36;
            anim = 16;
        } else if (size == 4) {
            frame = 0x38;
            anim = 22;
        } else if (size == 5) {
            frame = 0x3a;
            anim = 28;
        } else {
            frame = 0x32;
            anim = 4;
            size = 1;
        }
        foe = sub_02032c38(info->uid);
        icon = sub_020306ec(foe->species);
        type = foe->type;
        enemy = 1;
    } else {
        Mon02059940 *mon;

        frame = 0x32;
        mon = sub_02053e6c(info->uid);
        icon = sub_020306ec(mon->species);
        type = mon->type;
        size = 1;
        anim = 4;
        enemy = 1;
    }

    view->size = size;
    sub_02059888(view, x, y);
    sub_02058b9c(frame, view->pos.x.px, view->pos.y.px, 2, 0, view->sprFrame);
    sub_02058eb8(view->sprFrame);
    if (enemy == 1) {
        view->flags |= 0x80;
    }
    sub_020597b8(view, anim);

    SetHpPos(view);
    view->hp.value = info->shownHp;
    view->hp.unkC = info->maxHp;
    view->hp.max = info->maxHp;
    view->hp.x = view->posHp.x.px;
    view->hp.y = view->posHp.y.px;
    sub_0205353c(&view->hp);

    if (view->unit <= 5) {
        SetMpPos(view);
        view->mp.value = info->shownMp;
        view->mp.unkC = info->maxMp;
        view->mp.max = info->maxMp;
        view->mp.x = view->posMp.x.px;
        view->mp.y = view->posMp.y.px;
        sub_0205353c(&view->mp);
    }

    view->sprType = idx + 0x15;
    SetTypePos(view);
    sub_02058b9c(0x93, view->posType.x.px, view->posType.y.px, 4, 0, view->sprType);
    sub_02058eb8(view->sprType);
    if (info->ailment == 0xff) {
        sub_020590cc(view->sprType, type);
    } else if (info->ailment != 5) {
        sub_020590cc(view->sprType, info->ailment + 9);
    } else {
        sub_020590cc(view->sprType, type);
    }

    view->sprIcon = idx + 0xd;
    SetIconPos(view);
    sub_02058b9c(icon, view->posIcon.x.px, view->posIcon.y.px, slot, 0, view->sprIcon);
    sub_02058eb8(view->sprIcon);

    if (info->hp <= 0) {
        view->flags |= 0x40;
        view->state = 3;
    }

    sub_0203d86c(info->level, 2, str, 0);
    str[2] = 0xffff;
    SetLevelPos(view);
    sub_02052e94(&view->level, str);
    sub_02052648(&view->level, view->posLevel.x.px, view->posLevel.y.px);
    view->flags |= 0x11;
}