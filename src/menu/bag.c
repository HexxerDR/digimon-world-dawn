/* The bag. All things share one number range (FIRST_ITEM_ID ... in menu.h): items are kept in stacks of up to 99, each piece of equipment
 * has a slot and an id of its own and knows its wearer, key items are there once. Bag_AddItems, Bag_HasRoom and
 * Bag_HasItem take any number.
 *
 * arm9 0x0205ECC8-0x0205FAF0, 32 functions, no data of its own. The bag stands in the save data: gSaveData.equipment
 * (99 slots, 0x02139854), itemStacks (57, 0x02139CF8) and keyItems (131 ids, 0x02139EC0). */
#include "types.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/text.h"

/* ---- constants ---- */

enum {
    FAMILY_ANY = 10     /* EquipNeeds.family */
};

/* The ids of a Digimon and of a piece of equipment: 0 and -1 both mean none. The ROM keeps the -1 in a register for the
 * whole function; the functions below have a variable for it (none). */

/* ---- types ---- */

/* the start of an equipment record (Equip_GetRecord): who can wear it */
typedef struct {
    u8 pad0[2];
    u8 minLevel;
    u8 family;
} EquipNeeds;

/* the DigimonData as Bag_CanEquip reads it */
typedef struct {
    u8 pad0[0x1a];
    u8 family;
    u8 pad1b[0x5b];
    s16 level;
} EquipWearer;

/* a slot of gSaveData.equipment as the compare function reads it: the kind with sign */
typedef struct {
    s32 id;
    s16 kind;
    s16 pad6;
    s32 owner;
} SortedEquip;

/* ---- the functions of this file ---- */

s32 Bag_FindFreeEquipSlot(void);
s32 Bag_HasEquip(s32 kind);
ItemSlot *Bag_FindEquip(s32 equipId);
s32 Bag_FindFreeStack(void);
s32 Bag_FindStack(u32 item);
s32 Bag_FindFreeKeyItem(void);
s32 Bag_FindKeyItem(u32 item);
u16 *Bag_AddKeyItem(u16 item);
s32 Bag_RemoveKeyItem(u32 item);
void Bag_SortEquip(s32 unused);
s32 Bag_SortEquipList(s32 unused, ItemSlot *equips);
s32 Bag_CompareEquip(SortedEquip *a, SortedEquip *b);

/* ---- functions ---- */

/* number of the highest set bit */
static inline s32 ilog2(s32 x)
{
    s32 bit;

    asm { clz x, x }
    bit = 31 - x;
    return bit;
}

/* 0x0205ECC8 puts count things into the bag, or takes them out when count is negative. Returns how many did not fit or were
   not there; for key items always 0. Taking out does nothing for equipment (Bag_RemoveEquip does that). Farm goods go to
   Goods_Add. */
s32 Bag_AddItems(u16 item, s16 count)
{
    s16 left = count;
    s32 isDone;

    if (count == 0) {
        return 0;
    }
    if (count < 0) {
        left *= -1;
    }
    if (item < FIRST_ITEM_ID) {
        return (s16)(Goods_Add(item) == 0);
    }
    if (item >= FIRST_ITEM_ID && item < FIRST_EQUIP_ID) {
        for (; left > 0; left--) {
            if (count > 0) {
                isDone = (s32)Bag_ChangeStack(item, 1);
            } else if (count < 0) {
                isDone = (s32)Bag_ChangeStack(item, -1);
            }
            if (isDone == 0) {
                return left;
            }
        }
    } else if (item >= FIRST_EQUIP_ID && item < FIRST_KEY_ITEM_ID) {
        for (; left > 0; left--) {
            if (count > 0 && Bag_AddEquip(item) == 0) {
                return left;
            }
        }
    } else if (item >= FIRST_KEY_ITEM_ID && item < ITEM_IDS_END) {
        if (count > 0 && Bag_AddKeyItem(item) == 0) {
            return 0;
        }
        if (count < 0) {
            Bag_RemoveKeyItem(item);
            return 0;
        }
    }
    return 0;
}

/* 0x0205EE2C do count things fit into the bag? Oddity of the original: for an item that has a stack already the answer is 0. */
u8 Bag_HasRoom(u32 item, s32 count)
{
    s32 index;
    s32 newCount;
    BagStack *stacks;

    if (count <= 0) {
        return 0;
    }
    if (item < FIRST_ITEM_ID) {
        return 1;
    }
    if (item >= FIRST_ITEM_ID && item < FIRST_EQUIP_ID) {
        stacks = gSaveData.itemStacks;
        index = Bag_FindStack(item);
        if (index == -1) {
            if (count > 0) {
                index = Bag_FindFreeStack();
                if (index == -1) {
                    return 0;
                }
                newCount = (s16)(count + stacks[index].count);
                if (newCount > BAG_STACK_MAX || newCount < 0) {
                    return 0;
                }
                return 1;
            }
            return 0;
        }
    } else if (item >= FIRST_EQUIP_ID && item < FIRST_KEY_ITEM_ID) {
        index = Bag_CountFreeEquipSlots();
        if (index == 0) {
            return 0;
        }
        if (count < 0) {
            return 0;
        }
        return index >= count;
    } else if (item >= FIRST_KEY_ITEM_ID && item < ITEM_IDS_END) {
        index = Bag_FindKeyItem(item);
        if (index != -1) {
            return 0;
        }
        index = Bag_FindFreeKeyItem();
        return index != -1;
    }
    return 0;
}

/* 0x0205EF5C is at least one of it in the bag? (1 for all farm goods) */
u8 Bag_HasItem(u16 item)
{
    if (item < FIRST_ITEM_ID) {
        return 1;
    }
    if (item >= FIRST_ITEM_ID && item < FIRST_EQUIP_ID) {
        return Bag_FindStack(item) != -1;
    }
    if (item >= FIRST_EQUIP_ID && item < FIRST_KEY_ITEM_ID) {
        return Bag_HasEquip(item) != 0;
    }
    if (item >= FIRST_KEY_ITEM_ID && item < ITEM_IDS_END) {
        return Bag_FindKeyItem(item) != -1;
    }
    return 0;
}

/* 0x0205EFFC number of a free slot for equipment, -1 = none */
s32 Bag_FindFreeEquipSlot(void)
{
    s32 i;
    ItemSlot *equip;

    for (i = 0, equip = gSaveData.equipment; i < BAG_EQUIPS; i++, equip++) {
        if (equip->kind == NO_ITEM) {
            return i;
        }
    }
    return -1;
}

/* 0x0205F034 */
s32 Bag_CountFreeEquipSlots(void)
{
    s32 i;
    s32 count;
    ItemSlot *equip;

    for (i = 0, count = 0, equip = gSaveData.equipment; i < BAG_EQUIPS; i++, equip++) {
        if (equip->kind == NO_ITEM) {
            count++;
        }
    }
    return count;
}

/* 0x0205F06C is there a piece of this kind, worn or not? */
s32 Bag_HasEquip(s32 kind)
{
    s32 i;
    ItemSlot *equip;

    for (i = 0, equip = gSaveData.equipment; i < BAG_EQUIPS; i++, equip++) {
        if (equip->id != 0 && kind == equip->kind) {
            return 1;
        }
    }
    return 0;
}

/* 0x0205F0AC adds one piece of equipment with a new id and sorts; 0 = no room. The pointer it returns is that of the slot
   before the sorting, so it may show another piece. */
void *Bag_AddEquip(u16 kind)
{
    ItemSlot *equips = gSaveData.equipment;
    s32 i = Bag_FindFreeEquipSlot();

    if (i == -1) {
        return 0;
    }
    equips[i].id = SaveData_NextId();
    equips[i].kind = kind;
    equips[i].owner = 0;
    Bag_SortEquip(0);
    return &equips[i];
}

/* 0x0205F0FC removes the piece with this id; 0 = not found */
s32 Bag_RemoveEquip(s32 equipId)
{
    s32 i;
    ItemSlot *equips = gSaveData.equipment;

    for (i = 0; i < BAG_EQUIPS; i++) {
        if (equipId == equips[i].id) {
            break;
        }
    }
    if (i == BAG_EQUIPS) {
        return 0;
    }
    for (; i < BAG_EQUIPS - 1; i++) {
        equips[i].id = equips[i + 1].id;
        equips[i].kind = equips[i + 1].kind;
        equips[i].owner = equips[i + 1].owner;
    }
    equips[BAG_EQUIPS - 1].id = 0;
    equips[BAG_EQUIPS - 1].kind = NO_ITEM;
    equips[BAG_EQUIPS - 1].owner = 0;
    return 1;
}

/* 0x0205F190 the piece number place (0 to 2) that a Digimon of the player wears, in the order of the bag; 0 = none */
void *Bag_GetEquipOf(s32 digimonId, s32 place)
{
    s32 none = -1;
    s32 i;
    s32 count;
    ItemSlot *equips = gSaveData.equipment;

    if (digimonId == 0 || digimonId == none) {
        return 0;
    }
    for (count = 0, i = 0; i < BAG_EQUIPS; i++) {
        if (equips[i].id != 0 && equips[i].id != none &&digimonId == equips[i].owner) {
            if (count == place) {
                return &equips[i];
            }
            count++;
        }
    }
    return 0;
}

/* 0x0205F204 takes a piece off a Digimon and returns it; 0 = there was none */
void *Bag_TakeOffEquip(s32 digimonId, s32 place)
{
    s32 none = -1;
    ItemSlot *equip;

    if (digimonId == 0 || digimonId == none) {
        return 0;
    }
    equip = Bag_GetEquipOf(digimonId, place);
    if (equip == 0) {
        return 0;
    }
    equip->owner = 0;
    return equip;
}

/* 0x0205F234 the piece with this id, or 0 */
ItemSlot *Bag_FindEquip(s32 equipId)
{
    s32 none = -1;
    s32 i;
    ItemSlot *equips = gSaveData.equipment;

    if (equipId == 0 || equipId == none) {
        return 0;
    }
    for (i = 0; i < BAG_EQUIPS; i++) {
        if (equips[i].id != 0 && equips[i].id != none && equipId == equips[i].id) {
            return &equips[i];
        }
    }
    return 0;
}

/* 0x0205F294 number of a free stack, -1 = none */
s32 Bag_FindFreeStack(void)
{
    s32 i;
    BagStack *stacks = gSaveData.itemStacks;

    for (i = 0; i < BAG_STACKS; i++) {
        if (stacks[i].id == NO_ITEM) {
            return i;
        }
    }
    return -1;
}

/* 0x0205F2CC number of the stack of an item, -1 = none */
s32 Bag_FindStack(u32 item)
{
    s32 i;
    BagStack *stacks = gSaveData.itemStacks;

    for (i = 0; i < BAG_STACKS; i++) {
        if (item == stacks[i].id) {
            return i;
        }
    }
    return -1;
}

/* 0x0205F300 adds change (can be negative) to the stack of an item, at most 99. A new stack is put in its place by item
   number, an empty one is removed. Returns the stack; 0 = no room, nothing to take, or the stack is empty now. */
void *Bag_ChangeStack(u16 item, s16 change)
{
    s32 j;
    BagStack *stacks;
    BagStack *stack;
    BagStack *previous;
    BagStack *changed;
    u8 swap[sizeof(BagStack)];
    s32 index;

    if (item < FIRST_ITEM_ID || item >= FIRST_EQUIP_ID) {
        return 0;
    }
    stacks = gSaveData.itemStacks;
    index = Bag_FindStack(item);
    if (index == -1) {
        if (change > 0) {
            index = Bag_FindFreeStack();
            if (index == -1) {
                return 0;
            }
            stacks[index].instanceId = SaveData_NextId();
            stack = &stacks[index];
            stack->id = item;
            for (j = index; j > 0; j--, stack--) {
                if (stacks[j].id < stacks[j - 1].id) {
                    index = j - 1;
                    MI_CpuCopy8(stack, swap, sizeof(BagStack));
                    previous = &stacks[index];
                    MI_CpuCopy8(previous, stack, sizeof(BagStack));
                    MI_CpuCopy8(swap, previous, sizeof(BagStack));
                }
            }
        } else {
            return 0;
        }
    }
    stacks[index].count += change;
    changed = &stacks[index];
    if (changed->count <= 0) {
        stacks[index].instanceId = 0;
        changed->id = NO_ITEM;
        changed->count = 0;
        for (; index < BAG_STACKS - 1; index++) {
            stacks[index].instanceId = stacks[index + 1].instanceId;
            stacks[index].id = stacks[index + 1].id;
            stacks[index].count = stacks[index + 1].count;
        }
        return 0;
    }
    if (changed->count >= BAG_STACK_MAX) {
        changed->count = BAG_STACK_MAX;
    }
    return (BagStack *)((u8 *)stacks + index * sizeof(BagStack)); /* not changed: the ROM computes the address again */
}

/* 0x0205F498 the stack of an item, or 0 */
void *Bag_GetStack(u16 item)
{
    BagStack *stacks = gSaveData.itemStacks;
    s32 i = Bag_FindStack(item);

    if (i == -1) {
        return 0;
    }
    return &stacks[i];
}

/* 0x0205F4BC */
s32 Bag_FindFreeKeyItem(void)
{
    s32 i;
    u16 *keyItems = gSaveData.keyItems;

    for (i = 0; i < BAG_KEY_ITEMS; i++) {
        if (keyItems[i] == NO_ITEM) {
            return i;
        }
    }
    return -1;
}

/* 0x0205F4F4 place of a key item in the bag, -1 = not there */
s32 Bag_FindKeyItem(u32 item)
{
    s32 i;
    u16 *keyItems = gSaveData.keyItems;

    for (i = 0; i < BAG_KEY_ITEMS; i++) {
        if (item == keyItems[i]) {
            return i;
        }
    }
    return -1;
}

/* 0x0205F528 adds a key item, once; returns its place, 0 = no room */
u16 *Bag_AddKeyItem(u16 item)
{
    u16 *keyItems = gSaveData.keyItems;
    s32 i = Bag_FindKeyItem(item);

    if (i != -1) {
        return &keyItems[i];
    }
    i = Bag_FindFreeKeyItem();
    if (i == -1) {
        return 0;
    }
    keyItems[i] = item;
    return &keyItems[i];
}

/* 0x0205F56C leaves a gap; 0 = it was not there */
s32 Bag_RemoveKeyItem(u32 item)
{
    u16 *keyItems = gSaveData.keyItems;
    s32 i = Bag_FindKeyItem(item);

    if (i != -1) {
        keyItems[i] = NO_ITEM;
        return 1;
    }
    return 0;
}

/* 0x0205F5A0 */
s16 Bag_CountStacks(void)
{
    s32 i = 0;
    s32 count = 0;
    BagStack *stacks = gSaveData.itemStacks;

    for (; i < BAG_STACKS; i++) {
        if (stacks[i].id != NO_ITEM && stacks[i].instanceId != 0) {
            count++;
        }
    }
    return count;
}

/* 0x0205F5E8 pieces of equipment, worn or not */
s16 Bag_CountEquip(void)
{
    s32 i;
    s32 count;
    ItemSlot *equip;

    for (i = 0, count = 0, equip = gSaveData.equipment; i < BAG_EQUIPS; i++, equip++) {
        u16 kind = equip->kind;
        if (kind != NO_ITEM && kind >= FIRST_EQUIP_ID && kind <= FIRST_KEY_ITEM_ID - 1) {
            count++;
        }
    }
    return count;
}

/* 0x0205F638 */
s16 Bag_CountKeyItems(void)
{
    s32 i;
    s32 count;
    u16 *keyItems = gSaveData.keyItems;

    for (i = 0, count = 0; i < BAG_KEY_ITEMS; i++) {
        if (keyItems[i] != NO_ITEM) {
            count++;
        }
    }
    return count;
}

/* 0x0205F678 writes the items of the stacks into a list for a menu, as numbers that count from FIRST_ITEM_ID; the rest of
   the 57 places is -1. Returns how many. */
s16 Bag_ListStacks(s16 *list, BagStack *stacks)
{
    s32 i;
    s32 count;

    memset(list, -1, BAG_STACKS * sizeof(s16));
    for (i = 0, count = 0; i < BAG_STACKS; i++) {
        if (stacks[i].id != NO_ITEM && stacks[i].instanceId != 0) {
            list[count] = stacks[i].id - FIRST_ITEM_ID;
            count++;
        }
    }
    return count;
}

/* 0x0205F6E0 the same for the kinds of the equipment, counting from FIRST_EQUIP_ID; 99 places */
s16 Bag_ListEquipKinds(void *list, ItemSlot *equip)
{
    u16 *kinds = list;
    s32 i;
    s32 count;

    memset(kinds, -1, BAG_EQUIPS * sizeof(u16));
    for (i = 0, count = 0; i < BAG_EQUIPS; i++, equip++) {
        if (equip->kind != NO_ITEM && equip->id != 0) {
            kinds[count] = equip->kind - FIRST_EQUIP_ID;
            count++;
        }
    }
    return count;
}

/* 0x0205F748 the same with pointers to the slots; the rest is 0 */
s16 Bag_ListEquip(ItemSlot **list, ItemSlot *equip)
{
    s32 i;
    s32 count;

    memset(list, 0, BAG_EQUIPS * sizeof(ItemSlot *));
    for (i = 0, count = 0; i < BAG_EQUIPS; i++, equip++) {
        if (equip->kind != NO_ITEM && equip->id != 0) {
            list[count] = equip;
            count++;
        }
    }
    return count;
}

/* 0x0205F7A4 the same for the key items, counting from FIRST_KEY_ITEM_ID; 131 places */
s16 Bag_ListKeyItems(s16 *list, u16 *keyItems)
{
    s32 i;
    s32 count;

    memset(list, -1, BAG_KEY_ITEMS * sizeof(s16));
    for (i = 0, count = 0; i < BAG_KEY_ITEMS; i++) {
        if (keyItems[i] != NO_ITEM) {
            list[count] = keyItems[i] - FIRST_KEY_ITEM_ID;
            count++;
        }
    }
    return count;
}

/* 0x0205F804 kind of the piece number place that a Digimon wears, or NO_ITEM */
u16 Bag_GetEquipKindOf(s32 digimonId, u8 place)
{
    ItemSlot *equip = Bag_GetEquipOf(digimonId, place);

    if (equip != 0) {
        return equip->kind;
    }
    return NO_ITEM;
}

/* 0x0205F820 gives the piece equipId to a Digimon and takes off what it wore at this place; 0 = it can't wear it, or
   another one wears it */
s32 Bag_Equip(s32 digimonId, s32 equipId, s32 place)
{
    s32 i;
    ItemSlot *newEquip;
    ItemSlot *oldEquip;
    ItemSlot *equips;
    s32 none = -1;

    if (digimonId == 0 || digimonId == none) {
        return 0;
    }
    if (equipId == 0 || equipId == none) {
        return 0;
    }
    if (Bag_CanEquip(digimonId, equipId) == 0) {
        return 0;
    }
    equips = gSaveData.equipment;
    for (i = 0; i < BAG_EQUIPS; i++) {
        if (equipId == equips[i].id) {
            newEquip = &equips[i];
            break;
        }
    }
    oldEquip = Bag_GetEquipOf(digimonId, place);
    if (oldEquip == 0) {
        if (newEquip->owner == 0 || newEquip->owner == -1 || newEquip->owner == digimonId) {
            newEquip->owner = digimonId;
            return 1;
        }
    } else if (newEquip->owner == 0 || newEquip->owner == none) {
        oldEquip->owner = 0;
        newEquip->owner = digimonId;
        return 1;
    }
    return 0;
}

/* 0x0205F8FC does the Digimon have the level and the family for this piece? */
u32 Bag_CanEquip(s32 digimonId, s32 equipId)
{
    EquipWearer *digimon = Digimon_Find(digimonId);
    ItemSlot *equip;
    EquipNeeds *needs;

    if (digimon == 0) {
        return 0;
    }
    equip = Bag_FindEquip(equipId);
    if (equip == 0) {
        return 0;
    }
    needs = Equip_GetRecord(equip->kind);
    if (digimon->level >= needs->minLevel && (needs->family == FAMILY_ANY || digimon->family == needs->family)) {
        return 1;
    }
    return 0;
}

/* 0x0205F960 sorts the equipment of the bag; the parameter has no effect */
void Bag_SortEquip(s32 unused)
{
    Bag_SortEquipList(unused, gSaveData.equipment);
}

/* 0x0205F974 sorts 99 slots with Bag_CompareEquip and returns how many are used */
s32 Bag_SortEquipList(s32 unused, ItemSlot *equips)
{
    s32 stackSize;
    s16 *stack;
    s32 count = BAG_EQUIPS;
    s16 i;

    if (ilog2(count) <= 0) {
        stackSize = 4;
    } else {
        stackSize = (ilog2(count) + 1) * 4 * 2;
    }
    stack = Video_AllocForFrame(stackSize);
    /* the ROM compares unused with 0 here and uses nothing of the result */
    MATH_QSort(equips, BAG_EQUIPS, sizeof(ItemSlot), Bag_CompareEquip, (unused == 0 ? stack : stack));
    for (i = 0; i < BAG_EQUIPS; i++) {
        if (equips[i].id == 0) {
            return i;
        }
    }
    return i;
}

/* 0x0205FA10 order of the equipment: by class (weapon, armor, accessory), then by name, then the worn ones first; free slots at the end */
s32 Bag_CompareEquip(SortedEquip *a, SortedEquip *b)
{
    s32 classA;
    s32 classB;
    s32 order;
    u16 *nameA;
    u16 *nameB;

    if (a->id == 0 && b->id == 0) {
        return 0;
    }
    if (a->id == 0 && b->id != 0) {
        return 1;
    }
    if (a->id != 0 && b->id == 0) {
        return -1;
    }
    classA = Equip_GetIconAnim(a->kind);
    classB = Equip_GetIconAnim(b->kind);
    if (classA > classB) {
        return 1;
    }
    if (classA < classB) {
        return -1;
    }
    nameA = Item_GetName(a->kind);
    nameB = Item_GetName(b->kind);
    order = Text_Compare(nameA, nameB);
    if (order != 0) {
        return order;
    }
    if (a->owner == 0 && b->owner != 0) {
        return 1;
    }
    if (a->owner != 0 && b->owner == 0) {
        return -1;
    }
    return 0;
}
