/* Queued sprites: changes to a sprite are only noted in an entry and carried out by QueuedSprite_UpdateAll, once per frame. A sprite has an
 * id: 0 to 0x7f = place on the main screen, 0x80 to 0xfd = place + 0x80 on the sub screen; 0xff and 0xfe ask for any free place on the main
 * and the sub screen, and the entry gets the real id when the sprite is made. "Entry" in a function's name: it takes the number
 * that QueuedSprite_Create returned instead of the id.
 *
 * arm9 0x02058908-0x020592D4, 27 functions, with the table of the entries.
 * QueuedSprite_Create and QueuedSprite_CreateNow clear y.h.lo twice and never x.h.lo: a mistake of the original. */
#include "types.h"
#include "shared/common.h"
#include "shared/sprites.h"

/* QueuedSprite.flags; QS_SET_ = has to be carried out */
enum {
    QS_USED = 1,
    QS_VISIBLE = 2,
    QS_MOVING = 4,
    QS_CREATE_NEXT = 0x10000,       /* becomes QS_CREATE one frame later */
    QS_CREATE = 0x20000,
    QS_SHOW = 0x40000,
    QS_HIDE = 0x80000,
    QS_SET_POS = 0x100000,
    QS_MOVE_ENDS = 0x200000,        /* after framesLeft; else it goes on for ever */
    QS_DELETE_AT_END = 0x400000,    /* of the movement */
    QS_SET_PALETTE = 0x1000000,
    QS_SET_PRIORITY = 0x2000000,
    QS_SET_ORDER = 0x4000000,
    QS_SET_ANIM = 0x8000000,
    QS_ON_SUB = 0x80000000
};

enum {
    NUM_QUEUED_SPRITES = 256,
    FIRST_SUB_ID = 0x80,
    ANY_SUB_ID = 0xfe,
    ANY_MAIN_ID = 0xff,
    MOVE_FOREVER = 0xffff           /* QueuedSprite_Move: instead of the number of frames */
};

typedef struct {
    s32 x;
    s32 y;
} SpriteSpeed;

/* A sprite with its pending changes */
typedef struct {
    u32 flags;                      /* 0x00: QS_... */
    u32 index;                      /* 0x04: own number, only written */
    u16 image;                      /* 0x08 */
    u8 padA[2];
    s32 id;                         /* 0x0c */
    u16 palette;                    /* 0x10 */
    u16 paletteRow;                 /* 0x12: in the palette file, see Sprite_CreateMain */
    Split32 x;                      /* 0x14: pixels in the upper half */
    Split32 y;                      /* 0x18 */
    SpriteSpeed speed;              /* 0x1c: added to x, y */
    u16 framesLeft;                 /* 0x24 */
    u16 wait;                       /* 0x26: frames until the movement starts */
    u8 priority;                    /* 0x28 */
    u8 order;                       /* 0x29 */
    u16 anim;                       /* 0x2a */
} QueuedSprite;

/* the record of the sprite itself (Sprite in sprites.c), only what this file sets */
typedef struct {
    u8 pad0[0x1d];
    u8 order;                       /* 0x1d */
    u8 pad1e[0xa];
    u8 palette;                     /* 0x28 */
    u8 paletteRow;                  /* 0x29 */
    u8 pad2a[6];
    u8 anim;                        /* 0x30 */
} SpriteLook;

/* 0x0216CF6C .bss */
QueuedSprite gQueuedSprites[NUM_QUEUED_SPRITES];

u8 *QueuedSprite_GetSprite(s32 id);
void QueuedSprite_MakeSprite(QueuedSprite *entry);
void QueuedSprite_ApplyPalette(QueuedSprite *entry);
void QueuedSprite_ApplyPriority(QueuedSprite *entry);
void QueuedSprite_ApplyOrder(QueuedSprite *entry);
void QueuedSprite_ApplyAnim(QueuedSprite *entry);

static inline s32 QueuedSprite_IsUsed(QueuedSprite *entry)
{
    s32 isUsed;

    if (entry->flags & QS_USED) {
        isUsed = 1;
    } else {
        isUsed = 0;
    }
    return isUsed;
}

/* 0x02058908 moves the sprites and carries out all pending changes; a screen calls it once per frame */
void QueuedSprite_UpdateAll(void)
{
    s32 i;
    s32 isAtEnd;
    QueuedSprite *entry;

    entry = gQueuedSprites;
    for (i = 0; i < NUM_QUEUED_SPRITES; i++, entry++) {
        if ((entry->flags & QS_USED) == 0) {
            continue;
        }
        isAtEnd = 0;
        if (entry->flags & QS_MOVING) {
            if (entry->wait != 0) {
                entry->wait--;
            } else {
                entry->x.w += entry->speed.x;
                entry->y.w += entry->speed.y;
                if (entry->flags & QS_MOVE_ENDS) {
                    entry->framesLeft--;
                    if (entry->framesLeft == 0) {
                        isAtEnd = 1;
                        entry->flags &= ~QS_MOVE_ENDS;
                        if (entry->flags & QS_DELETE_AT_END) {
                            QueuedSprite_Delete(entry->id);
                            entry->flags &= ~QS_DELETE_AT_END;
                        }
                    }
                }
                entry->flags |= QS_SET_POS;
            }
        }
        if (entry->flags & QS_CREATE) {
            entry->flags &= ~QS_CREATE;
            QueuedSprite_MakeSprite(entry);
        }
        if (entry->flags & QS_CREATE_NEXT) {
            entry->flags = (entry->flags & ~QS_CREATE_NEXT) | QS_CREATE;
        } else {
            if (entry->flags & QS_SET_POS) {
                if (entry->flags & QS_ON_SUB) {
                    Sprite_SetPosSub(entry->id - FIRST_SUB_ID, entry->x.h.hi, entry->y.h.hi);
                } else {
                    Sprite_SetPosMain(entry->id, entry->x.h.hi, entry->y.h.hi);
                }
                entry->flags &= ~QS_SET_POS;
            }
            if (entry->flags & QS_SET_PALETTE) {
                QueuedSprite_ApplyPalette(entry);
                entry->flags &= ~QS_SET_PALETTE;
            }
            if (entry->flags & QS_SET_PRIORITY) {
                QueuedSprite_ApplyPriority(entry);
                entry->flags &= ~QS_SET_PRIORITY;
            }
            if (entry->flags & QS_SET_ORDER) {
                QueuedSprite_ApplyOrder(entry);
                entry->flags &= ~QS_SET_ORDER;
            }
            if (entry->flags & QS_SET_ANIM) {
                QueuedSprite_ApplyAnim(entry);
                entry->flags &= ~QS_SET_ANIM;
            }
            if (entry->flags & QS_SHOW) {
                if (entry->flags & QS_ON_SUB) {
                    Sprite_ClearFlagsSub(entry->id - FIRST_SUB_ID, SPRITE_HIDDEN);
                } else {
                    Sprite_ClearFlagsMain(entry->id, SPRITE_HIDDEN);
                }
                entry->flags = (entry->flags & ~QS_SHOW) | QS_VISIBLE;
            }
            if (entry->flags & QS_HIDE) {
                if (entry->flags & QS_ON_SUB) {
                    Sprite_SetFlagsSub(entry->id - FIRST_SUB_ID, SPRITE_HIDDEN);
                } else {
                    Sprite_SetFlagsMain(entry->id, SPRITE_HIDDEN);
                }
                entry->flags &= ~QS_HIDE;
                entry->flags &= ~QS_VISIBLE;
            }
        }
        if (isAtEnd == 1) {
            entry->flags &= ~QS_MOVING;
        }
    }
}

/* 0x02058B74 forgets all entries; sprites that exist stay */
void QueuedSprite_InitAll(void)
{
    s32 i;
    QueuedSprite *entry = gQueuedSprites;

    for (i = 0; i < NUM_QUEUED_SPRITES; i++, entry++) {
        entry->flags = 0;
        entry->index = i;
    }
}

/* 0x02058B9C notes a new sprite, which starts hidden (QueuedSprite_Show). Returns the number of the entry, not the id; an id that exists
   already is returned as it is; -1 = no free entry. */
s32 QueuedSprite_Create(u16 image, s16 x, s16 y, u16 palette, u16 paletteRow, long id)
{
    s32 i;
    QueuedSprite *entry;

    if (id != ANY_MAIN_ID && id != ANY_SUB_ID && QueuedSprite_Find(id) != 0) {
        return id;
    }
    entry = gQueuedSprites;
    for (i = 0; i < NUM_QUEUED_SPRITES; i++, entry++) {
        if (QueuedSprite_IsUsed(entry) == 0) {
            entry->flags = 0;
            entry->flags |= QS_USED;
            entry->image = image;
            entry->x.h.hi = x;
            entry->y.h.lo = 0;
            entry->y.h.hi = y;
            entry->y.h.lo = 0;
            entry->palette = palette;
            entry->paletteRow = paletteRow;
            entry->priority = 0;
            entry->order = 0;
            entry->anim = 0;
            entry->id = id;
            entry->flags |= QS_CREATE_NEXT | QS_HIDE;
            return i;
        }
    }
    return -1;
}

/* 0x02058C64 makes the sprite at once, still hidden from the next update on, and returns its id; -1 = no free entry */
s32 QueuedSprite_CreateNow(u16 image, s16 x, s16 y, u16 palette, u16 paletteRow, s32 id)
{
    s32 i;
    QueuedSprite *entry;

    entry = gQueuedSprites;
    for (i = 0; i < NUM_QUEUED_SPRITES; i++, entry++) {
        if (QueuedSprite_IsUsed(entry) == 0) {
            entry->flags = 0;
            entry->flags |= QS_USED;
            entry->image = image;
            entry->x.h.hi = x;
            entry->y.h.lo = 0;
            entry->y.h.hi = y;
            entry->y.h.lo = 0;
            entry->palette = palette;
            entry->paletteRow = paletteRow;
            entry->priority = 0;
            entry->order = 0;
            entry->anim = 0;
            entry->id = id;
            if (id < FIRST_SUB_ID || id == ANY_MAIN_ID) {
                if (entry->id != ANY_MAIN_ID) {
                    Sprite_CreateAtMain(entry->image, entry->x.h.hi, entry->y.h.hi, entry->palette, entry->paletteRow,
                                        entry->id);
                } else {
                    entry->id = Sprite_CreateMain(entry->image, entry->x.h.hi, entry->y.h.hi, entry->palette,
                                                  entry->paletteRow);
                }
            } else {
                if (entry->id != ANY_SUB_ID) {
                    Sprite_CreateAtSub(entry->image, entry->x.h.hi, entry->y.h.hi, entry->palette, entry->paletteRow,
                                       entry->id - FIRST_SUB_ID);
                } else {
                    entry->id = Sprite_CreateSub(entry->image, entry->x.h.hi, entry->y.h.hi, entry->palette,
                                                 entry->paletteRow) + FIRST_SUB_ID;
                }
                entry->flags |= QS_ON_SUB;
            }
            entry->flags |= QS_HIDE;
            return entry->id;
        }
    }
    return -1;
}

/* 0x02058DCC deletes the sprite at once; 0 = no such id */
s32 QueuedSprite_Delete(s32 id)
{
    QueuedSprite *entry = QueuedSprite_Find(id);

    if (entry != 0) {
        if (entry->flags & QS_ON_SUB) {
            Sprite_DeleteSub(entry->id - FIRST_SUB_ID);
            entry->flags &= ~QS_USED;
            return 1;
        }
        Sprite_DeleteMain(entry->id);
        entry->flags &= ~QS_USED;
        return 1;
    }
    return 0;
}

/* 0x02058E28 1 = the sprite exists and does not wait to be made any more */
s32 QueuedSprite_IsCreated(s32 id)
{
    QueuedSprite *entry = QueuedSprite_Find(id);

    if (entry != 0) {
        if ((entry->flags & QS_CREATE_NEXT) || (entry->flags & QS_CREATE)) {
            return 0;
        }
        return 1;
    }
    return 0;
}

/* 0x02058E64 the entry with this id, or 0 */
void *QueuedSprite_Find(s32 id)
{
    s32 i;
    QueuedSprite *entry = gQueuedSprites;

    for (i = 0; i < NUM_QUEUED_SPRITES; i++, entry++) {
        if ((entry->flags & QS_USED) && entry->id == id) {
            return entry;
        }
    }
    return 0;
}

/* 0x02058EA4 the entry with this number */
void *QueuedSprite_GetEntry(s32 index)
{
    return &gQueuedSprites[index];
}

/* 0x02058EB8 */
void QueuedSprite_Show(s32 id)
{
    QueuedSprite *entry = QueuedSprite_Find(id);

    if (entry != 0) {
        entry->flags |= QS_SHOW;
        if (entry->flags & QS_HIDE) {
            entry->flags &= ~QS_HIDE;
        }
    }
}

/* 0x02058EE4 */
void QueuedSprite_ShowEntry(s32 index)
{
    QueuedSprite *entry = &gQueuedSprites[index];

    entry->flags |= QS_SHOW;
    if (entry->flags & QS_HIDE) {
        entry->flags &= ~QS_HIDE;
    }
}

/* 0x02058F10 */
void QueuedSprite_Hide(s32 id)
{
    QueuedSprite *entry = QueuedSprite_Find(id);

    if (entry != 0) {
        entry->flags |= QS_HIDE;
        if (entry->flags & QS_SHOW) {
            entry->flags &= ~QS_SHOW;
        }
    }
}

/* 0x02058F3C pixels */
void QueuedSprite_SetPos(s32 id, s16 x, s16 y)
{
    QueuedSprite *entry = QueuedSprite_Find(id);

    if (entry != 0) {
        entry->x.h.hi = x;
        entry->x.h.lo = 0;
        entry->y.h.hi = y;
        entry->y.h.lo = 0;
        entry->flags |= QS_SET_POS;
    }
}

/* 0x02058F78 moves a sprite by (x, y) per frame, in 1/65536 pixels, for frames frames or MOVE_FOREVER, after wait frames;
 * deleteAtEnd 1 = it then disappears */
void QueuedSprite_Move(s32 deleteAtEnd, s32 id, Split32 x, Split32 y, u16 frames, u16 wait)
{
    QueuedSprite *entry = QueuedSprite_Find(id);

    if (entry != 0) {
        entry->speed.x = x.w;
        entry->speed.y = y.w;
        entry->framesLeft = frames;
        entry->wait = wait;
        entry->flags |= QS_MOVING;
        if (frames < MOVE_FOREVER) {
            entry->flags |= QS_MOVE_ENDS;
        }
        if (deleteAtEnd == 1) {
            entry->flags |= QS_DELETE_AT_END;
        }
    }
}

/* 0x02058FFC the id must exist: there is no check */
void QueuedSprite_SetPalette(s32 id, u16 palette, u16 paletteRow)
{
    QueuedSprite *entry = QueuedSprite_Find(id);

    entry->palette = palette;
    entry->paletteRow = paletteRow;
    entry->flags |= QS_SET_PALETTE;
}

/* 0x02059024 priority against the backgrounds, 0 = in front */
void QueuedSprite_SetPriority(s32 id, u8 priority)
{
    QueuedSprite *entry = QueuedSprite_Find(id);

    if (entry != 0) {
        entry->priority = priority;
        entry->flags |= QS_SET_PRIORITY;
    }
}

/* 0x0205904C */
void QueuedSprite_SetEntryPriority(s32 index, u8 priority)
{
    QueuedSprite *entry = &gQueuedSprites[index];

    entry->priority = priority;
    entry->flags |= QS_SET_PRIORITY;
}

/* 0x02059074 order among the sprites; the id must exist: there is no check */
void QueuedSprite_SetOrder(s32 id, u8 order)
{
    QueuedSprite *entry = QueuedSprite_Find(id);

    entry->order = order;
    entry->flags |= QS_SET_ORDER;
}

/* 0x02059094 */
void QueuedSprite_SetEntryOrder(s32 index, u8 order)
{
    QueuedSprite *entry = &gQueuedSprites[index];

    entry->order = order;
    entry->flags |= QS_SET_ORDER;
}

/* 0x020590BC the animation that was set last; the id must exist: there is no check */
u16 QueuedSprite_GetAnim(s32 id)
{
    QueuedSprite *entry = QueuedSprite_Find(id);

    return entry->anim;
}

/* 0x020590CC */
void QueuedSprite_SetAnim(s32 id, u16 anim)
{
    QueuedSprite *entry = QueuedSprite_Find(id);

    if (entry != 0) {
        entry->anim = anim;
        entry->flags |= QS_SET_ANIM;
    }
}

/* 0x020590F4 */
void QueuedSprite_SetEntryAnim(s32 index, u16 anim)
{
    QueuedSprite *entry = &gQueuedSprites[index];

    entry->anim = anim;
    entry->flags |= QS_SET_ANIM;
}

/* 0x0205911C the sprite itself (a Sprite of sprites.c), or 0 */
u8 *QueuedSprite_GetSprite(s32 id)
{
    QueuedSprite *entry = QueuedSprite_Find(id);
    s32 spriteId;

    if (entry == 0) {
        return 0;
    }
    spriteId = entry->id;
    if (id < FIRST_SUB_ID) {
        return Sprite_GetMain(spriteId);
    }
    return Sprite_GetSub(spriteId - FIRST_SUB_ID);
}

/* 0x02059154 makes the sprite of an entry, hidden, and stores the real id for ANY_MAIN_ID and ANY_SUB_ID */
void QueuedSprite_MakeSprite(QueuedSprite *entry)
{
    s32 id = entry->id;

    if (id < FIRST_SUB_ID || id == ANY_MAIN_ID) {
        if (id != ANY_MAIN_ID) {
            Sprite_CreateAtMain(entry->image, entry->x.h.hi, entry->y.h.hi, entry->palette, entry->paletteRow, id);
        } else {
            entry->id = Sprite_CreateMain(entry->image, entry->x.h.hi, entry->y.h.hi, entry->palette, entry->paletteRow);
        }
        Sprite_SetFlagsMain(entry->id, SPRITE_HIDDEN);
    } else {
        if (id != ANY_SUB_ID) {
            Sprite_CreateAtSub(entry->image, entry->x.h.hi, entry->y.h.hi, entry->palette, entry->paletteRow,
                               id - FIRST_SUB_ID);
        } else {
            entry->id = Sprite_CreateSub(entry->image, entry->x.h.hi, entry->y.h.hi, entry->palette, entry->paletteRow)
                        + FIRST_SUB_ID;
        }
        entry->flags |= QS_ON_SUB;
        Sprite_SetFlagsSub(entry->id - FIRST_SUB_ID, SPRITE_HIDDEN);
    }
    entry->flags &= ~QS_VISIBLE;
}

/* 0x0205924C carries out QS_SET_PALETTE */
void QueuedSprite_ApplyPalette(QueuedSprite *entry)
{
    SpriteLook *sprite = (SpriteLook *)QueuedSprite_GetSprite(entry->id);

    sprite->palette = entry->palette;
    sprite->paletteRow = entry->paletteRow;
}

/* 0x02059270 carries out QS_SET_PRIORITY */
void QueuedSprite_ApplyPriority(QueuedSprite *entry)
{
    if (entry->id < FIRST_SUB_ID) {
        Sprite_SetPriorityMain(entry->id, entry->priority);
    } else {
        Sprite_SetPrioritySub(entry->id - FIRST_SUB_ID, entry->priority);
    }
}

/* 0x0205929C carries out QS_SET_ORDER */
void QueuedSprite_ApplyOrder(QueuedSprite *entry)
{
    SpriteLook *sprite = (SpriteLook *)QueuedSprite_GetSprite(entry->id);

    sprite->order = entry->order;
}

/* 0x020592B8 carries out QS_SET_ANIM */
void QueuedSprite_ApplyAnim(QueuedSprite *entry)
{
    SpriteLook *sprite = (SpriteLook *)QueuedSprite_GetSprite(entry->id);

    sprite->anim = entry->anim;
}
