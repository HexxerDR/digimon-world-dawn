/* The panels of a battle: for each Digimon a frame with face, level, HP and MP gauge and an icon for its type or its ailment. Overlay 2
 * uses them. "unit" is the number of a Digimon in the battle (0 to 5 the player's, 6 to 11 the other side), "slot" the place of
 * its panel (0 to 7).
 *
 * arm9 0x020592D4-0x0205A710, 24 functions in ROM order, with the file's own data.
 *   .bss    0x0216FB6C-0x02170E60: slot list (8), moved flags (12), 12 BattleStat, 8 BattlePanel */
#include "types.h"
#include "shared/battle.h"
#include "shared/battle_work.h"
#include "shared/common.h"
#include "shared/graphics.h"
#include "shared/save.h"
#include "shared/save_data.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* BattlePanel.flags */
enum {
    PANEL_USED = 1,
    PANEL_MOVING = 2,
    PANEL_DELETE_AT_END = 4,    /* of the movement */
    PANEL_NO_LEVEL = 8,         /* the level is not drawn; nothing in this file sets it, the end of a movement clears it */
    PANEL_DRAWN = 0x10,         /* drawn in this frame, so the parts need no update */
    PANEL_CHANGED = 0x20,
    PANEL_DARK = 0x40,          /* the Digimon has fallen */
    PANEL_OTHER_SIDE = 0x80     /* no MP gauge */
};

/* places in BattlePanel.pos; 1, 3 and 8 are only cleared */
enum {
    PART_FRAME = 0,
    PART_HP = 2,
    PART_MP = 4,
    PART_ICON = 5,
    PART_FACE = 6,
    PART_LEVEL = 7
};

/* gBattlePanelChanged */
enum {
    UNIT_UNCHANGED = 0,
    UNIT_CHANGES = 1,           /* draw it anew */
    UNIT_CHANGED_ONCE = 2       /* the same, but BattlePanel_TakeChanged clears it */
};

/* pictures of the frames: that of an enemy grows with the number of its parts */
enum {
    IMAGE_PANEL_OWN = 0x30,
    IMAGE_PANEL_ENEMY = 0x32,
    IMAGE_PANEL_ENEMY_2_PARTS = 0x34,
    IMAGE_PANEL_ENEMY_3_PARTS = 0x36,
    IMAGE_PANEL_ENEMY_4_PARTS = 0x38,
    IMAGE_PANEL_ENEMY_5_PARTS = 0x3a
};

enum {
    NUM_PANELS = 8,
    NO_SLOT = -1,

    /* ids of the queued sprites and palettes of the sprites, plus the slot */
    PANEL_FRAME_SPRITE = 5,
    PANEL_FACE_SPRITE = 0xd,
    PANEL_ICON_SPRITE = 0x15,
    PANEL_NO_SPRITE = 0xff,
    PANEL_PALETTE = 5,

    GAUGE_HP = 0,
    GAUGE_MP = 1,

    PANEL_DARKNESS = -11,
    GAUGE_FRAMES = 30,
    ANIM_FIRST_AILMENT = 9      /* of the icon; before it come the types */
};

/* 32-bit position of something on the screen; the pixel is the upper half */
typedef struct Pos {
    Split32 x;
    Split32 y;
} Pos;

/* the Text of windows.c, 0x28 bytes */
typedef struct TextBox {
    s32 flags;
    s16 bg;             /* 4 = sprites */
    s16 palette;
    u8 pad08[2];
    u16 tile;           /* 0xffff = take new ones */
    s16 font;
    u8 pad0e[4];
    s16 width;          /* tiles */
    s16 height;
    u8 pad16[6];
    s32 buffer;         /* 0 = take memory */
    s32 map;
    s16 priority;
    u16 objPriority;
} TextBox;

/* what Font_GetMain gives: the Graphic of windows.c, only the member used here */
typedef struct FontWidth {
    u8 pad0[0xe];
    u16 width;          /* 0x0e: of a letter, pixels */
} FontWidth;

/* the Gauge of the same file, 0xA4 bytes */
typedef struct Gauge {
    u8 kind;            /* GAUGE_HP, GAUGE_MP */
    u8 bg;
    u16 tile;
    u8 palette;
    u8 backColor;
    u8 width;           /* tiles */
    u8 pad07;
    s32 value;      /* 0x08 */
    s32 value2;
    s32 max;        /* 0x10 */
    u16 objPriority;
    s16 priority;
    s16 x;          /* 0x18 */
    s16 y;          /* 0x1A */
    u8 pad1c[0xa4 - 0x1c];
} Gauge;

/* sprites of one battle unit: eight at 0x0216FD60 */
typedef struct BattlePanel {
    u8 flags;           /* 0x000: PANEL_... */
    s8 unit;            /* 0x001 */
    u16 darkenWait;     /* 0x002: frames until the panel of a fallen Digimon becomes dark */
    u8 size;            /* 0x004: 1-5, parts of the enemy: the frame is wider */
    u8 frameSprite;     /* 0x005 */
    u8 iconSprite;      /* 0x006 */
    u8 faceSprite;      /* 0x007 */
    u8 pad8[0x54];
    TextBox level;      /* 0x05C */
    Gauge hp;           /* 0x084 */
    Gauge mp;           /* 0x128 */
    u16 moveFrames;     /* 0x1CC */
    u16 moveWait;       /* 0x1CE */
    Pos pos[9];         /* 0x1D0: PART_... */
    s32 speedX;         /* 0x218 */
    s32 speedY;         /* 0x21C */
} BattlePanel;          /* 0x220 */

/* the start of an enemy record (02032C38) */
typedef struct Enemy {
    u16 species;        /* 0x00 */
    u8 pad2;
    u8 type;            /* 0x03 */
} Enemy;

/* .bss (defined from the highest address down) */
/* 0x0216FD60 */
BattlePanel gBattlePanels[NUM_PANELS];
/* 0x0216FB80 */
BattleStat gBattlePanelStats[BATTLE_UNITS];
/* 0x0216FB74 by unit: UNIT_UNCHANGED to UNIT_CHANGED_ONCE */
u8 gBattlePanelChanged[BATTLE_UNITS];
/* 0x0216FB6C by slot: the unit, -1 = free */
s8 gBattlePanelUnits[NUM_PANELS];

s32 BattlePanel_TakeSlot(s8 unit);
s32 BattlePanel_FreeSlot(s32 unit);
void BattlePanel_Redraw(s32 unit);

/* The next five put a part of the panel at its distance from the frame. BattlePanel_Create and BattlePanel_SetPos use them.
   The five arms in each, also where they are equal, are confirmed by Digimon World DS: the same text (there dx is declared before
   dy) compiles to its version of BattlePanel_SetPos, 0x0207D638. */
static inline void BattlePanel_PlaceHp(BattlePanel *panel)
{
    s32 dy;
    s32 dx;

    if (panel->size == 1) {
        dx = 16;
        dy = -16;
    } else if (panel->size == 2) {
        dx = 16;
        dy = -16;
    } else if (panel->size == 3) {
        dx = 16;
        dy = -16;
    } else if (panel->size == 4) {
        dx = 16;
        dy = -16;
    } else {
        dx = 16;
        dy = -16;
    }
    panel->pos[PART_HP].x.h.hi = panel->pos[PART_FRAME].x.h.hi + dx;
    panel->pos[PART_HP].y.h.hi = panel->pos[PART_FRAME].y.h.hi + dy;
}

static inline void BattlePanel_PlaceMp(BattlePanel *panel)
{
    s32 dy;
    s32 dx;

    if (panel->size == 1) {
        dx = 16;
        dy = -8;
    } else if (panel->size == 2) {
        dx = 0;
        dy = 0;
    } else if (panel->size == 3) {
        dx = 0;
        dy = 0;
    } else if (panel->size == 4) {
        dx = 0;
        dy = 0;
    } else {
        dx = 0;
        dy = 0;
    }
    panel->pos[PART_MP].x.h.hi = panel->pos[PART_FRAME].x.h.hi + dx;
    panel->pos[PART_MP].y.h.hi = panel->pos[PART_FRAME].y.h.hi + dy;
}

static inline void BattlePanel_PlaceIcon(BattlePanel *panel)
{
    s32 dy;
    s32 dx;

    if (panel->size == 1) {
        dx = 0;
        dy = -24;
    } else if (panel->size == 2) {
        dx = 16;
        dy = -24;
    } else if (panel->size == 3) {
        dx = 40;
        dy = -24;
    } else if (panel->size == 4) {
        dx = 64;
        dy = -24;
    } else {
        dx = 88;
        dy = -24;
    }
    panel->pos[PART_ICON].x.h.hi = panel->pos[PART_FRAME].x.h.hi + dx;
    panel->pos[PART_ICON].y.h.hi = panel->pos[PART_FRAME].y.h.hi + dy;
}

static inline void BattlePanel_PlaceFace(BattlePanel *panel)
{
    s32 dy;
    s32 dx;

    if (panel->size == 1) {
        dx = 16;
        dy = -48;
    } else if (panel->size == 2) {
        dx = 32;
        dy = -48;
    } else if (panel->size == 3) {
        dx = 56;
        dy = -48;
    } else if (panel->size == 4) {
        dx = 80;
        dy = -48;
    } else {
        dx = 104;
        dy = -48;
    }
    panel->pos[PART_FACE].x.h.hi = panel->pos[PART_FRAME].x.h.hi + dx;
    panel->pos[PART_FACE].y.h.hi = panel->pos[PART_FRAME].y.h.hi + dy;
}

static inline void BattlePanel_PlaceLevel(BattlePanel *panel)
{
    s32 dy;
    s32 dx;

    if (panel->size == 1) {
        dx = 6;
        dy = -24;
    } else if (panel->size == 2) {
        dx = 22;
        dy = -24;
    } else if (panel->size == 3) {
        dx = 46;
        dy = -24;
    } else if (panel->size == 4) {
        dx = 70;
        dy = -24;
    } else {
        dx = 94;
        dy = -24;
    }
    panel->pos[PART_LEVEL].x.h.hi = panel->pos[PART_FRAME].x.h.hi + dx;
    panel->pos[PART_LEVEL].y.h.hi = panel->pos[PART_FRAME].y.h.hi + dy;
}

/* Mistake of the original: the y of entries 2 and 3 is never cleared, that of entry 4 three times instead (the ROM stores it at
   0x02059ECC, 0x02059ED4 and 0x02059EDC). BattlePanel_SetStartPos has the same. */
static inline void BattlePanel_ClearPos(BattlePanel *panel)
{
    panel->pos[0].x.w = panel->pos[0].y.w = 0;
    panel->pos[1].x.w = panel->pos[1].y.w = 0;
    panel->pos[2].x.w = panel->pos[4].y.w = 0;
    panel->pos[3].x.w = panel->pos[4].y.w = 0;
    panel->pos[4].x.w = panel->pos[4].y.w = 0;
    panel->pos[5].x.w = panel->pos[5].y.w = 0;
    panel->pos[6].x.w = panel->pos[6].y.w = 0;
    panel->pos[7].x.w = panel->pos[7].y.w = 0;
    panel->pos[8].x.w = panel->pos[8].y.w = 0;
}

/* 0x020592D4 one frame of all panels: lets the shown HP and MP run to the real ones, moves the panels and draws what has changed */
void BattlePanel_UpdateAll(void)
{
    s32 unit;
    u8 *changed = gBattlePanelChanged;
    BattleStat *stat = gBattlePanelStats;
    BattlePanel *panel;
    s32 slot;

    for (unit = 0; unit < BATTLE_UNITS; unit++, changed++, stat++) {
        *changed = UNIT_UNCHANGED;
        if (stat->hpFrames != 0) {
            *changed = UNIT_CHANGES;
            stat->hpMoving.w += stat->hpStep.w;
            stat->shownHp = stat->hpMoving.h.hi;
            stat->hpFrames--;
            if (stat->hpFrames == 0) {
                stat->shownHp = stat->hp;
            }
        }
        if (stat->mpFrames != 0) {
            *changed = UNIT_CHANGES;
            stat->mpMoving.w += stat->mpStep.w;
            stat->shownMp = stat->mpMoving.h.hi;
            stat->mpFrames--;
            if (stat->mpFrames == 0) {
                stat->shownMp = stat->mp;
            }
        }
        if (stat->ailment != stat->shownAilment) {
            stat->shownAilment = stat->ailment;
            BattlePanel_RedrawIcon(unit);
        }
    }
    panel = &gBattlePanels[NUM_PANELS - 1];
    for (slot = NUM_PANELS - 1; slot >= 0; panel--, slot--) {
        if ((panel->flags & PANEL_CHANGED) != 0) {
            if (gBattlePanelChanged[panel->unit] == UNIT_UNCHANGED) {
                gBattlePanelChanged[panel->unit] = UNIT_CHANGED_ONCE;
            }
            if ((panel->flags & PANEL_DRAWN) == 0) {
                panel->flags &= ~PANEL_CHANGED;
            }
        }
        if ((panel->flags & PANEL_USED) == 0) {
            continue;
        }
        if ((panel->flags & PANEL_DARK) != 0 && panel->darkenWait != 0) {
            panel->darkenWait--;
            if (panel->darkenWait == 0) {
                Palette_SetBrightnessMain((BattlePanel_FindSlot(panel->unit) + PANEL_PALETTE) * 16 + COLORS_OBJ, 16,
                                          PANEL_DARKNESS);
                Palette_MarkChangedMain();
            }
        }
        if ((panel->flags & PANEL_MOVING) != 0) {
            if (panel->moveWait != 0) {
                panel->moveWait--;
            }
            if (panel->moveFrames != 0 && panel->moveWait == 0) {
                panel->pos[PART_FRAME].x.w += panel->speedX;
                panel->pos[PART_FRAME].y.w += panel->speedY;
                QueuedSprite_SetPos(panel->frameSprite, panel->pos[PART_FRAME].x.h.hi, panel->pos[PART_FRAME].y.h.hi);
                panel->pos[PART_HP].x.w += panel->speedX;
                panel->pos[PART_HP].y.w += panel->speedY;
                panel->pos[PART_MP].x.w += panel->speedX;
                panel->pos[PART_MP].y.w += panel->speedY;
                if (panel->iconSprite != PANEL_NO_SPRITE) {
                    panel->pos[PART_ICON].x.w += panel->speedX;
                    panel->pos[PART_ICON].y.w += panel->speedY;
                    QueuedSprite_SetPos(panel->iconSprite, panel->pos[PART_ICON].x.h.hi, panel->pos[PART_ICON].y.h.hi);
                }
                panel->pos[PART_FACE].x.w += panel->speedX;
                panel->pos[PART_FACE].y.w += panel->speedY;
                QueuedSprite_SetPos(panel->faceSprite, panel->pos[PART_FACE].x.h.hi, panel->pos[PART_FACE].y.h.hi);
                panel->pos[PART_LEVEL].x.w += panel->speedX;
                panel->pos[PART_LEVEL].y.w += panel->speedY;
                panel->moveFrames--;
                if (panel->moveFrames == 0) {
                    panel->flags &= ~PANEL_MOVING;
                    panel->flags &= ~PANEL_NO_LEVEL;
                    if ((panel->flags & PANEL_DELETE_AT_END) != 0) {
                        BattlePanel_Delete(panel->unit);
                    }
                }
            }
        }
        if ((panel->flags & PANEL_USED) == 0) {
            continue;
        }
        if ((panel->flags & PANEL_DRAWN) == 0 && BattlePanel_TakeChanged(panel->unit) == 1) {
            BattlePanel_Redraw(panel->unit);
        }
        if ((panel->flags & PANEL_DRAWN) == 0) {
            Gauge_MoveSprites(&panel->hp, panel->pos[PART_HP].x.h.hi, panel->pos[PART_HP].y.h.hi);
            if (panel->unit <= BATTLE_LAST_OWN) {
                Gauge_MoveSprites(&panel->mp, panel->pos[PART_MP].x.h.hi, panel->pos[PART_MP].y.h.hi);
            }
            if ((panel->flags & PANEL_NO_LEVEL) == 0) {
                Text_UpdateSprites(&panel->level, panel->pos[PART_LEVEL].x.h.hi, panel->pos[PART_LEVEL].y.h.hi);
            }
        } else {
            panel->flags &= ~PANEL_DRAWN;
        }
    }
}

/* 0x0205967C frees all slots and prepares the texts for the levels */
void BattlePanel_InitAll(void) {
    s32 i;
    FontWidth *font;

    for (i = 0; i < NUM_PANELS; i++) {
        gBattlePanelUnits[i] = -1;
        gBattlePanels[i].flags = 0;
        font = Font_GetMain(FONT_S2);
        gBattlePanels[i].level.bg = BG_SPRITES;
        gBattlePanels[i].level.palette = 0;
        gBattlePanels[i].level.tile = TEXT_NEW_TILES;
        gBattlePanels[i].level.font = FONT_S2;
        gBattlePanels[i].level.width = (font->width * 2 + 8) / 8;   /* two digits */
        gBattlePanels[i].level.height = 1;
        gBattlePanels[i].level.buffer = 0;
        gBattlePanels[i].level.map = 0;
        gBattlePanels[i].level.priority = 0;
        gBattlePanels[i].level.objPriority = 0;
        gBattlePanels[i].level.flags = DRAW_FIXED_WIDTH;
        Text_Init(&gBattlePanels[i].level);
    }
}

/* 0x02059724 the counterpart of BattlePanel_InitAll */
void BattlePanel_FreeTexts(void) {
    s32 i;

    for (i = 0; i < NUM_PANELS; i++) {
        Text_Free(&gBattlePanels[i].level);
    }
}

/* 0x02059750 the shown values of a unit */
void *BattlePanel_GetStat(s8 unit) {
    return &gBattlePanelStats[unit];
}

/* 0x02059764 */
void *BattlePanel_Get(u8 slot) {
    return &gBattlePanels[slot];
}

/* 0x02059778 has the unit changed? This clears a single change. */
s32 BattlePanel_TakeChanged(s32 unit) {
    u8 changed = gBattlePanelChanged[unit];

    if (changed == UNIT_UNCHANGED) {
        return 0;
    }
    if (changed == UNIT_CHANGED_ONCE) {
        gBattlePanelChanged[unit] = UNIT_UNCHANGED;
    }
    return 1;
}

/* 0x020597A4 */
void BattlePanel_MarkChanged(s32 unit) {
    gBattlePanelChanged[unit] = UNIT_CHANGES;
}

/* 0x020597B8 prepares the gauges of a panel, width in tiles; the other side gets none for MP */
void BattlePanel_InitGauges(void *panelArg, s32 width) {
    BattlePanel *panel = panelArg;
    Gauge *gauge = &panel->hp;

    gauge->kind = GAUGE_HP;
    gauge->bg = BG_SPRITES;
    gauge->tile = TEXT_NEW_TILES;
    gauge->palette = 1;
    gauge->backColor = 0;
    gauge->width = width;
    gauge->value = 0;
    gauge->value2 = 0;
    gauge->max = 1;
    gauge->objPriority = 0;
    gauge->priority = 0;
    Gauge_InitMain(gauge);
    if (panel->flags & PANEL_OTHER_SIDE) {
        return;
    }
    gauge = &panel->mp;
    gauge->kind = GAUGE_MP;
    gauge->bg = BG_SPRITES;
    gauge->tile = TEXT_NEW_TILES;
    gauge->palette = 1;
    gauge->backColor = 0;
    gauge->width = width;
    gauge->value = 0;
    gauge->value2 = 0;
    gauge->max = 1;
    gauge->objPriority = 0;
    gauge->priority = 0;
    Gauge_InitMain(gauge);
}

/* 0x02059860 */
void BattlePanel_FreeGauges(void *panelArg)
{
    BattlePanel *panel = panelArg;
    if ((panel->flags & PANEL_OTHER_SIDE) == 0) {
        Gauge_Free(&panel->mp);
    }
    Gauge_Free(&panel->hp);
}

/* 0x02059888 sets the position of the frame; a panel for three or four parts begins 48 pixels further left. Mistake of the original: for
   five parts the offset is not set. */
void BattlePanel_SetStartPos(void *panelArg, s32 x, s32 y)
{
    BattlePanel *panel = panelArg;
    s32 offset;

    BattlePanel_ClearPos(panel);
    if (panel->size == 1 || panel->size == 2) {
        offset = 0;
    } else if (panel->size == 3 || panel->size == 4) {
        offset = -48;
    }
    panel->pos[PART_FRAME].x.h.hi = x + offset;
    panel->pos[PART_FRAME].y.h.hi = y;
}

/* 0x02059914 gives a unit a free slot; BattlePanel_Create needs that */
void BattlePanel_Reserve(s8 unit) {
    BattlePanel *panel = &gBattlePanels[BattlePanel_TakeSlot(unit)];

    panel->unit = unit;
    panel->iconSprite = PANEL_NO_SPRITE;
}

/* 0x02059940 makes the panel of a unit at x, y (pixels) from its BattleStat */
void BattlePanel_Create(s8 unit, s16 x, s16 y)
{
    s32 gaugeWidth;
    s32 size;
    s32 frameImage;
    BattleStat *stat;
    BattlePanel *panel;
    s32 slot;
    u8 type;
    s32 facePalette;
    u8 isOtherSide;
    u16 faceImage;
    u16 levelText[10];

    slot = BattlePanel_FindSlot(unit);
    panel = &gBattlePanels[slot];
    stat = &gBattlePanelStats[panel->unit];
    facePalette = slot + PANEL_PALETTE;
    panel->darkenWait = 0;
    panel->flags = 0;
    panel->frameSprite = facePalette;
    if (panel->frameSprite != PANEL_NO_SPRITE) {
        QueuedSprite_Delete(panel->frameSprite);
    }

    if (panel->unit <= BATTLE_LAST_OWN) {
        DigimonData *digimon;

        frameImage = IMAGE_PANEL_OWN;
        digimon = Digimon_Find(stat->id);
        faceImage = Species_GetFace(digimon->species);
        type = digimon->family;
        size = 1;
        gaugeWidth = 4;
        isOtherSide = 0;
    } else if (!(BattleSetup_GetFlags() & BATTLE_FLAG_LINK)) {
        Enemy *enemy;

        size = MultiEnemy_CountParts(stat->id);
        if (size == 2) {
            frameImage = IMAGE_PANEL_ENEMY_2_PARTS;
            gaugeWidth = 10;
        } else if (size == 3) {
            frameImage = IMAGE_PANEL_ENEMY_3_PARTS;
            gaugeWidth = 16;
        } else if (size == 4) {
            frameImage = IMAGE_PANEL_ENEMY_4_PARTS;
            gaugeWidth = 22;
        } else if (size == 5) {
            frameImage = IMAGE_PANEL_ENEMY_5_PARTS;
            gaugeWidth = 28;
        } else {
            frameImage = IMAGE_PANEL_ENEMY;
            gaugeWidth = 4;
            size = 1;
        }
        enemy = Enemy_GetRecord(stat->id);
        faceImage = Species_GetFace(enemy->species);
        type = enemy->type;
        isOtherSide = 1;
    } else {
        DigimonData *digimon;

        frameImage = IMAGE_PANEL_ENEMY;
        digimon = LinkOpponent_FindDigimon(stat->id);
        faceImage = Species_GetFace(digimon->species);
        type = digimon->family;
        size = 1;
        gaugeWidth = 4;
        isOtherSide = 1;
    }

    panel->size = size;
    BattlePanel_SetStartPos(panel, x, y);
    QueuedSprite_Create(frameImage, panel->pos[PART_FRAME].x.h.hi, panel->pos[PART_FRAME].y.h.hi, 2, 0, panel->frameSprite);
    QueuedSprite_Show(panel->frameSprite);
    if (isOtherSide == 1) {
        panel->flags |= PANEL_OTHER_SIDE;
    }
    BattlePanel_InitGauges(panel, gaugeWidth);

    BattlePanel_PlaceHp(panel);
    panel->hp.value = stat->shownHp;
    panel->hp.value2 = stat->maxHp;
    panel->hp.max = stat->maxHp;
    panel->hp.x = panel->pos[PART_HP].x.h.hi;
    panel->hp.y = panel->pos[PART_HP].y.h.hi;
    Gauge_UpdateSprites(&panel->hp);

    if (panel->unit <= BATTLE_LAST_OWN) {
        BattlePanel_PlaceMp(panel);
        panel->mp.value = stat->shownMp;
        panel->mp.value2 = stat->maxMp;
        panel->mp.max = stat->maxMp;
        panel->mp.x = panel->pos[PART_MP].x.h.hi;
        panel->mp.y = panel->pos[PART_MP].y.h.hi;
        Gauge_UpdateSprites(&panel->mp);
    }

    panel->iconSprite = slot + PANEL_ICON_SPRITE;
    BattlePanel_PlaceIcon(panel);
    QueuedSprite_Create(IMAGE_FAMILY_ICON, panel->pos[PART_ICON].x.h.hi, panel->pos[PART_ICON].y.h.hi, 4, 0, panel->iconSprite);
    QueuedSprite_Show(panel->iconSprite);
    /* two arms with the same call: the ROM has both */
    if (stat->ailment == AILMENT_NONE) {
        QueuedSprite_SetAnim(panel->iconSprite, type);
    } else if (stat->ailment != AILMENT_STUN) {
        QueuedSprite_SetAnim(panel->iconSprite, stat->ailment + ANIM_FIRST_AILMENT);
    } else {
        QueuedSprite_SetAnim(panel->iconSprite, type);
    }

    panel->faceSprite = slot + PANEL_FACE_SPRITE;
    BattlePanel_PlaceFace(panel);
    QueuedSprite_Create(faceImage, panel->pos[PART_FACE].x.h.hi, panel->pos[PART_FACE].y.h.hi, facePalette, 0, panel->faceSprite);
    QueuedSprite_Show(panel->faceSprite);

    if (stat->hp <= 0) {
        panel->flags |= PANEL_DARK;
        panel->darkenWait = 3;
    }

    Text_FromNumber(stat->level, 2, levelText, 0);
    levelText[2] = LETTER_END;
    BattlePanel_PlaceLevel(panel);
    Text_Redraw(&panel->level, levelText);
    Text_ShowAsSprites(&panel->level, panel->pos[PART_LEVEL].x.h.hi, panel->pos[PART_LEVEL].y.h.hi);
    panel->flags |= PANEL_DRAWN | PANEL_USED;
}

/* 0x02059E38 deletes the panel of a unit and frees its slot */
void BattlePanel_Delete(s8 unit)
{
    BattlePanel *panel = &gBattlePanels[BattlePanel_FindSlot(unit)];

    if ((panel->flags & PANEL_USED) == 0) {
        return;
    }
    QueuedSprite_Delete(panel->faceSprite);
    QueuedSprite_Delete(panel->iconSprite);
    QueuedSprite_Delete(panel->frameSprite);
    BattlePanel_FreeGauges(panel);
    panel->flags &= ~PANEL_USED;
    BattlePanel_FreeSlot(unit);
}

/* 0x02059E9C puts the panel of a unit at x, y (pixels) */
void BattlePanel_SetPos(s8 unit, s16 x, s16 y)
{
    BattlePanel *panel = &gBattlePanels[BattlePanel_FindSlot(unit)];

    BattlePanel_ClearPos(panel);

    panel->pos[PART_FRAME].x.h.hi = x;
    panel->pos[PART_FRAME].y.h.hi = y;
    QueuedSprite_SetPos(panel->frameSprite, panel->pos[PART_FRAME].x.h.hi, panel->pos[PART_FRAME].y.h.hi);

    BattlePanel_PlaceHp(panel);
    Gauge_MoveSprites(&panel->hp, panel->pos[PART_HP].x.h.hi, panel->pos[PART_HP].y.h.hi);

    if (panel->unit <= BATTLE_LAST_OWN) {
        BattlePanel_PlaceMp(panel);
        Gauge_MoveSprites(&panel->mp, panel->pos[PART_MP].x.h.hi, panel->pos[PART_MP].y.h.hi);
    }

    BattlePanel_PlaceIcon(panel);
    QueuedSprite_SetPos(panel->iconSprite, panel->pos[PART_ICON].x.h.hi, panel->pos[PART_ICON].y.h.hi);

    BattlePanel_PlaceFace(panel);
    QueuedSprite_SetPos(panel->faceSprite, panel->pos[PART_FACE].x.h.hi, panel->pos[PART_FACE].y.h.hi);

    BattlePanel_PlaceLevel(panel);
    Text_UpdateSprites(&panel->level, panel->pos[PART_LEVEL].x.h.hi, panel->pos[PART_LEVEL].y.h.hi);
}

/* 0x0205A134 moves the panel of a unit by (x, y) per frame, in 1/65536 pixels, for so many frames after so many frames of waiting;
   deleteAtEnd 1 = it then disappears */
void BattlePanel_Move(s32 deleteAtEnd, s8 unit, Split32 x, Split32 y, u16 frames, u16 wait)
{
    BattlePanel *panel = &gBattlePanels[BattlePanel_FindSlot(unit)];

    panel->speedX = x.w;
    panel->speedY = y.w;
    panel->moveFrames = frames;
    panel->moveWait = wait;
    panel->flags |= PANEL_MOVING;
    if (deleteAtEnd == 1) {
        panel->flags |= PANEL_DELETE_AT_END;
    }
}

/* 0x0205A1A8 1 = the panel does not move (any more) */
s32 BattlePanel_IsStill(s8 unit) {
    s32 slot = BattlePanel_FindSlot(unit);

    return (gBattlePanels[slot].flags & PANEL_MOVING) == 0;
}

/* 0x0205A1D4 priority of all parts against the backgrounds */
void BattlePanel_SetPriority(s8 unit, u16 priority)
{
    s32 slot = BattlePanel_FindSlot(unit);
    BattlePanel *panel = &gBattlePanels[slot];

    QueuedSprite_SetPriority(panel->frameSprite, priority);
    panel->hp.objPriority = priority;
    panel->mp.objPriority = priority;
    QueuedSprite_SetPriority(panel->iconSprite, priority);
    QueuedSprite_SetPriority(panel->faceSprite, priority);
    panel->level.objPriority = priority;
    gBattlePanels[slot].flags |= PANEL_CHANGED;
}

/* 0x0205A238 takes the values of one of the player's Digimon; the shown HP and MP run from oldHp and oldMp to them in half a second */
void BattlePanel_SetStat(s8 unit, s32 digimonId, s16 oldHp, s16 oldMp)
{
    BattleStat *stat = &gBattlePanelStats[unit];
    DigimonData *digimon = Digimon_Find(digimonId);

    stat->lastHp = oldHp;
    stat->shownHp = oldHp;
    stat->hp = digimon->hp;
    stat->maxHp = digimon->hpMax;
    stat->shownMp = oldMp;
    stat->mp = digimon->mp;
    stat->maxMp = digimon->mpMax;
    stat->shownAilment = AILMENT_NONE;
    stat->ailment = AILMENT_NONE;
    stat->level = digimon->level;
    stat->id = digimonId;
    if (stat->shownHp == stat->hp) {
        stat->hpFrames = 0;
    } else {
        stat->hpFrames = GAUGE_FRAMES;
        stat->hpMoving.w = 0;
        stat->hpMoving.h.hi = stat->shownHp;
        stat->hpStep.h.hi = stat->hp - stat->shownHp;
        stat->hpStep.w /= stat->hpFrames;
    }
    if (stat->shownMp == stat->mp) {
        stat->mpFrames = 0;
    } else {
        stat->mpFrames = GAUGE_FRAMES;
        stat->mpMoving.w = 0;
        stat->mpMoving.h.hi = stat->shownMp;
        stat->mpStep.h.hi = stat->mp - stat->shownMp;
        stat->mpStep.w /= stat->mpFrames;
    }
}

/* 0x0205A34C id of the queued sprite of the frame */
u8 BattlePanel_GetFrameSprite(s8 unit) {
    return BattlePanel_FindSlot(unit) + PANEL_FRAME_SPRITE;
}

/* 0x0205A360 takes a free slot for a unit, NO_SLOT = there is none */
s32 BattlePanel_TakeSlot(s8 unit)
{
    s8 slot;

    for (slot = 0; slot < NUM_PANELS; slot++) {
        if (gBattlePanelUnits[slot] == -1) {
            gBattlePanelUnits[slot] = unit;
            return slot;
        }
    }
    return NO_SLOT;
}

/* 0x0205A3AC 0 = the unit had none */
s32 BattlePanel_FreeSlot(s32 unit)
{
    s8 slot;

    for (slot = 0; slot < NUM_PANELS; slot++) {
        if (gBattlePanelUnits[slot] == unit) {
            gBattlePanelUnits[slot] = -1;
            return 1;
        }
    }
    return 0;
}

/* 0x0205A3F8 the slot of a unit, NO_SLOT = it has none */
s32 BattlePanel_FindSlot(s32 unit)
{
    s8 slot;

    for (slot = 0; slot < NUM_PANELS; slot++) {
        if (gBattlePanelUnits[slot] == unit) {
            return slot;
        }
    }
    return NO_SLOT;
}

/* 0x0205A434 draws gauges, level and icon of a panel anew; makes it dark when the Digimon has just fallen and light when it was revived */
void BattlePanel_Redraw(s32 unit)
{
    BattlePanel *panel;
    BattleStat *stat;
    u16 levelText[10];
    u16 type;

    panel = &gBattlePanels[BattlePanel_FindSlot(unit)];
    stat = &gBattlePanelStats[panel->unit];
    if (stat->lastHp > 0 && stat->shownHp <= 0) {
        Palette_SetBrightnessMain((BattlePanel_FindSlot(unit) + PANEL_PALETTE) * 16 + COLORS_OBJ, 16, PANEL_DARKNESS);
        Palette_MarkChangedMain();
        panel->flags |= PANEL_DARK;
        stat->ailment = AILMENT_NONE;
        stat->shownAilment = AILMENT_NONE;
    } else if (stat->lastHp <= 0 && stat->shownHp > 0) {
        Palette_SetBrightnessMain((BattlePanel_FindSlot(unit) + PANEL_PALETTE) * 16 + COLORS_OBJ, 16, 0);
        Palette_MarkChangedMain();
        panel->flags &= ~PANEL_DARK;
        stat->ailment = AILMENT_NONE;
        stat->shownAilment = AILMENT_NONE;
    }
    panel->hp.value = stat->shownHp;
    panel->hp.x = panel->pos[PART_HP].x.h.hi;
    panel->hp.y = panel->pos[PART_HP].y.h.hi;
    Gauge_UpdateSprites(&panel->hp);
    if (panel->unit <= BATTLE_LAST_OWN) {
        panel->mp.value = stat->shownMp;
        panel->mp.x = panel->pos[PART_MP].x.h.hi;
        panel->mp.y = panel->pos[PART_MP].y.h.hi;
        Gauge_UpdateSprites(&panel->mp);
    }
    if ((panel->flags & PANEL_NO_LEVEL) == 0) {
        Text_FromNumber(stat->level, 2, levelText, 0);
        levelText[2] = LETTER_END;
        Text_Redraw(&panel->level, levelText);
        Text_ShowAsSprites(&panel->level, panel->pos[PART_LEVEL].x.h.hi, panel->pos[PART_LEVEL].y.h.hi);
    }
    panel->flags |= PANEL_DRAWN;
    if (panel->unit <= BATTLE_LAST_OWN) {
        DigimonData *digimon = Digimon_Find(stat->id);
        type = digimon->family;
    } else if ((BattleSetup_GetFlags() & BATTLE_FLAG_LINK) == 0) {
        Enemy *enemy = Enemy_GetRecord(stat->id);
        type = enemy->type;
    } else {
        DigimonData *digimon = LinkOpponent_FindDigimon(stat->id);
        type = digimon->family;
    }
    if (stat->ailment == AILMENT_NONE) {
        QueuedSprite_SetAnim(panel->iconSprite, type);
    } else if (stat->ailment != AILMENT_STUN) {
        QueuedSprite_SetAnim(panel->iconSprite, stat->ailment + ANIM_FIRST_AILMENT);
    } else {
        QueuedSprite_SetAnim(panel->iconSprite, type);
    }
}

/* 0x0205A650 sets the icon of a panel: the ailment, or without one the type (family) of the Digimon */
void BattlePanel_RedrawIcon(s8 unit)
{
    s32 slot = BattlePanel_FindSlot(unit);
    BattlePanel *panel = &gBattlePanels[slot];
    BattleStat *stat = &gBattlePanelStats[panel->unit];
    u8 type;
    s32 ailment;

    panel->flags |= PANEL_DRAWN;
    if (panel->unit <= BATTLE_LAST_OWN) {
        DigimonData *digimon = Digimon_Find(stat->id);
        type = digimon->family;
    } else if ((BattleSetup_GetFlags() & BATTLE_FLAG_LINK) == 0) {
        Enemy *enemy = Enemy_GetRecord(stat->id);
        type = enemy->type;
    } else {
        DigimonData *digimon = LinkOpponent_FindDigimon(stat->id);
        type = digimon->family;
    }
    ailment = stat->ailment;
    if (ailment == AILMENT_NONE) {
        QueuedSprite_SetAnim(panel->iconSprite, type);
    } else if (ailment != AILMENT_STUN) {
        QueuedSprite_SetAnim(panel->iconSprite, ailment + ANIM_FIRST_AILMENT);
    } else {
        QueuedSprite_SetAnim(panel->iconSprite, type);
    }
}
