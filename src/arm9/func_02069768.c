#include "types.h"

typedef struct Mon02069768 {
    s32 uid;            /* 0x00 */
    s32 species;        /* 0x04 */
    u8 pad8[0x12];
    u8 unk1A;           /* 0x1A */
    u8 pad1B[0x21];
    s32 hp;             /* 0x3C */
    s32 maxHp;          /* 0x40 */
    s16 mp;             /* 0x44 */
    s16 maxMp;          /* 0x46 */
    u8 pad48[0x164 - 0x48];
} Mon02069768;

/* what the caller fills in */
typedef struct PanelParam02069768 {
    u8 bg;              /* 0x00 */
    u8 pad1;
    s16 x;              /* 0x02: tiles */
    s16 y;              /* 0x04 */
    s16 w;              /* 0x06 */
    s16 h;              /* 0x08 */
    u8 padA[2];
    Mon02069768 *mon;   /* 0x0C */
    u16 palFrame;       /* 0x10 */
    u16 palIcon;        /* 0x12 */
    u16 palMon;         /* 0x14 */
    u16 palGauge;       /* 0x16 */
    u16 unk18[5];       /* 0x18 */
    s16 priority;       /* 0x22 */
    s16 objX;           /* 0x24 */
    s16 objY;           /* 0x26 */
    u16 unk28;          /* 0x28 */
    u16 flags;          /* 0x2A: bit 0 = sub screen */
    u8 showStats;       /* 0x2C */
} PanelParam02069768;

typedef struct Gauge02069768 {
    u8 kind;            /* 0x00 */
    u8 x;               /* 0x01 */
    u16 y;              /* 0x02 */
    u8 pal;             /* 0x04 */
    u8 unk5;            /* 0x05 */
    u8 unk6;            /* 0x06 */
    u8 pad7;
    s32 value;          /* 0x08 */
    s32 min;            /* 0x0C */
    s32 max;            /* 0x10 */
    u8 pad14[0xA4 - 0x14];
} Gauge02069768;

typedef struct Panel02069768 {
    u8 bg;              /* 0x000 */
    u8 flags1;          /* 0x001 */
    s16 x;              /* 0x002 */
    s16 y;              /* 0x004 */
    s16 w;              /* 0x006 */
    s16 h;              /* 0x008 */
    u8 padA[2];
    Mon02069768 *mon;   /* 0x00C */
    s32 sprFrame;       /* 0x010 */
    s32 sprIcon;        /* 0x014 */
    s32 sprType;        /* 0x018 */
    s32 sprMon;         /* 0x01C */
    u16 palFrame;       /* 0x020 */
    u16 palIcon;        /* 0x022 */
    u16 palMon;         /* 0x024 */
    u16 palGauge;       /* 0x026 */
    s16 priority;       /* 0x028 */
    u16 unk2A[5];       /* 0x02A */
    s16 objX;           /* 0x034 */
    s16 objY;           /* 0x036 */
    u16 unk38;          /* 0x038 */
    u16 flags;          /* 0x03A */
    s16 nextY;          /* 0x03C */
    u8 pad3E[2];
    Gauge02069768 hp;   /* 0x040 */
    Gauge02069768 mp;   /* 0x0E4 */
    u8 unk188[6][0x28]; /* 0x188 */
    u8 unk278[3][0x28]; /* 0x278 */
    u8 showStats;       /* 0x2F0 */
    u8 pad2F1[3];
} Panel02069768;        /* 0x2F4 */

typedef struct StatParam02069768 {
    u8 bg;              /* 0x00 */
    s16 x;              /* 0x02 */
    s16 y;              /* 0x04 */
    s16 stats[4];       /* 0x06 */
    s16 objX;           /* 0x0E */
    s16 objY;           /* 0x10 */
    s16 unk12;          /* 0x12 */
    s16 flags;          /* 0x14 */
} StatParam02069768;

typedef struct BgPos02069768 {
    u8 pad0[0xE];
    s16 x;              /* 0x0E */
    s16 y;              /* 0x10 */
} BgPos02069768;

extern Panel02069768 g_arm9_0218099C[];

void sub_0201A154(void *dst, s32 value, s32 size);
BgPos02069768 *sub_0204fbdc(u8 bg);
s32 sub_0207aaa8(u16 res, s32 x, s32 y, u16 pal, u16 a);
s32 sub_0207a944(u16 res, s32 x, s32 y, u16 pal, u16 a);
void sub_0207c078(s32 spr, s8 anim, s32 a);
void sub_0207c034(s32 spr, s16 anim, s32 a);
void sub_0207d298(s32 spr, u16 priority);
void sub_0207d260(s32 spr, u16 priority);
s32 sub_02033448(u16 type, s32 x, s32 y, u16 pal, u16 a);
s32 sub_020333c4(u16 type, s32 x, s32 y, u16 pal, u16 a);
s32 sub_020335c0(s32 species, s32 x, s32 y, u16 pal, u16 a);
s32 sub_02033524(s32 species, s32 x, s32 y, u16 pal, u16 a);
void sub_02052f98(Gauge02069768 *gauge);
void sub_02052ec8(Gauge02069768 *gauge);
void sub_020075bc(const void *src, void *dst, s32 size);
Mon02069768 *sub_02032ae4(s32 uid);
s32 sub_02055020(s32 a, u32 uid, Mon02069768 *mon);
s32 sub_020550e8(s32 a, u32 uid, Mon02069768 *mon);
s32 sub_020551b0(s32 a, u32 uid, Mon02069768 *mon);
s32 sub_02055278(s32 a, u32 uid, Mon02069768 *mon);
void sub_0206af00(s16 idx, StatParam02069768 *param);

void func_arm9_02069768(s16 idx, PanelParam02069768 *param)
{
    Panel02069768 *panel = &g_arm9_0218099C[idx];
    BgPos02069768 *pos;
    s32 i;

    if (panel->flags1 & 1) {
        return;
    }
    panel->bg = param->bg;
    panel->flags1 = 3;
    panel->x = param->x;
    panel->y = param->y;
    panel->w = param->w;
    panel->h = param->h;
    panel->mon = param->mon;
    panel->palFrame = param->palFrame;
    panel->palIcon = param->palIcon;
    panel->palMon = param->palMon;
    panel->palGauge = param->palGauge;
    panel->priority = param->priority;
    for (i = 0; i < 5; i++) {
        panel->unk2A[i] = param->unk18[i];
    }
    panel->objX = param->objX;
    panel->objY = param->objY;
    panel->unk38 = param->unk28;
    panel->flags = param->flags;
    panel->nextY = 0x4c;

    sub_0201A154(panel->unk278[0], 0, 0x28);
    sub_0201A154(panel->unk278[1], 0, 0x28);
    sub_0201A154(panel->unk278[2], 0, 0x28);
    sub_0201A154(panel->unk188[0], 0, 0x28);
    sub_0201A154(panel->unk188[1], 0, 0x28);
    sub_0201A154(panel->unk188[2], 0, 0x28);
    sub_0201A154(panel->unk188[3], 0, 0x28);
    sub_0201A154(panel->unk188[4], 0, 0x28);
    sub_0201A154(panel->unk188[5], 0, 0x28);
    panel->showStats = param->showStats;
    pos = sub_0204fbdc(panel->bg);

    if (panel->flags & 1) {
        panel->sprFrame = sub_0207aaa8(0x1f3, (pos->x + panel->x) << 3, (pos->y + panel->y) << 3, param->palFrame, 0);
        sub_0207c078(panel->sprFrame, 0, -1);
        sub_0207d298(panel->sprFrame, panel->priority);
        panel->sprIcon = sub_0207aaa8(0x1ed, (pos->x + panel->x) << 3, (pos->y + (panel->y - 5)) << 3, param->palIcon, 0);
        sub_0207d298(panel->sprIcon, panel->priority + 1);
        panel->sprType = sub_02033448(panel->mon ? panel->mon->unk1A : 0, (pos->x + (panel->x + 9)) << 3,
                                      (pos->y + (panel->y - 2)) << 3, param->palMon, 0xffff);
        sub_0207d298(panel->sprIcon, panel->priority); /* original sets sprIcon again, not sprType */
        panel->sprMon = sub_020335c0(panel->mon ? panel->mon->species : 0, (pos->x + (panel->x + 9)) << 3,
                                     (pos->y + (panel->y - 2)) << 3, param->palMon, 0xffff);
        sub_0207d298(panel->sprMon, panel->priority);
    } else {
        panel->sprFrame = sub_0207a944(0x1f3, (pos->x + panel->x) << 3, (pos->y + panel->y) << 3, param->palFrame, 0);
        sub_0207c034(panel->sprFrame, 0, -1);
        sub_0207d260(panel->sprFrame, panel->priority);
        panel->sprIcon = sub_0207a944(0x1ed, (pos->x + panel->x) << 3, (pos->y + (panel->y - 5)) << 3, param->palIcon, 0);
        sub_0207d260(panel->sprIcon, panel->priority + 1);
        panel->sprType = sub_020333c4(panel->mon ? panel->mon->unk1A : 0, (pos->x + (panel->x + 9)) << 3,
                                      (pos->y + (panel->y - 2)) << 3, param->palMon, 0xffff);
        sub_0207d260(panel->sprType, panel->priority + 1);
        panel->sprMon = sub_02033524(panel->mon ? panel->mon->species : 0, (pos->x + (panel->x + 9)) << 3,
                                     (pos->y + (panel->y - 2)) << 3, param->palMon, 0xffff);
        sub_0207d260(panel->sprMon, panel->priority + 1);
    }

    panel->hp.kind = 0;
    panel->hp.x = panel->objX;
    panel->hp.y = panel->objY + 0x3b;
    panel->hp.pal = panel->palGauge;
    panel->hp.unk5 = 0;
    panel->hp.unk6 = 4;
    panel->hp.value = panel->mon ? panel->mon->hp : 0;
    panel->hp.min = 0;
    panel->hp.max = panel->mon ? panel->mon->maxHp : 0;
    if (panel->flags & 1) {
        sub_02052f98(&panel->hp);
    } else {
        sub_02052ec8(&panel->hp);
    }

    panel->mp.kind = 1;
    panel->mp.x = panel->objX;
    panel->mp.y = panel->objY + 0x3f;
    panel->mp.pal = panel->palGauge;
    panel->mp.unk5 = 0;
    panel->mp.unk6 = 4;
    panel->mp.value = panel->mon ? panel->mon->mp : 0;
    panel->mp.min = 0;
    panel->mp.max = panel->mon ? panel->mon->maxMp : 0;
    if (panel->flags & 1) {
        sub_02052f98(&panel->mp);
    } else {
        sub_02052ec8(&panel->mp);
    }

    if (panel->showStats) {
        StatParam02069768 stat;
        Mon02069768 mon;

        if (panel->mon) {
            sub_020075bc(panel->mon, &mon, sizeof(mon));
            if (sub_02032ae4(mon.uid) == 0) {
                mon.uid = 0;
            }
        }
        stat.bg = panel->bg;
        stat.x = panel->x + 9;
        stat.y = panel->y;
        stat.stats[0] = panel->mon ? sub_02055020(0, mon.uid, &mon) : 0;
        stat.stats[1] = panel->mon ? sub_020550e8(0, mon.uid, &mon) : 0;
        stat.stats[2] = panel->mon ? sub_020551b0(0, mon.uid, &mon) : 0;
        stat.stats[3] = panel->mon ? sub_02055278(0, mon.uid, &mon) : 0;
        stat.objX = panel->objX;
        stat.objY = panel->objY + panel->nextY;
        stat.unk12 = panel->unk38;
        stat.flags = panel->flags;
        sub_0206af00(idx, &stat);
        panel->nextY += 0x32;
    }
}