/* The shops. */
#ifndef SHARED_SHOP_H
#define SHARED_SHOP_H
#include "types.h"

struct Shop;

/* ---- constants ---- */

/* Numbers of the shops: below GOODS_SHOP_FIRST those of the farms, then one range for each kind */
enum {
    GOODS_SHOP_FIRST = 2,
    EQUIP_SHOP_FIRST = 10,
    ITEM_SHOP_FIRST = 0x12,
    ITEM_SHOP_END = 0x1a
};

/* ---- types ---- */

/* Tables of texts, as in digimon_tables.h */
typedef struct {
    u32 offset[86];
    u16 text[885];
} GoodsTexts;

typedef struct {
    u32 offset[114];
    u16 text[1569];
} ShopTexts;

/* ---- variables ---- */

extern const GoodsTexts gGoodsNames __attribute__((aligned(4)));    /* names of the farm goods, by Goods_GetNameNumber */
extern const ShopTexts gShopTexts __attribute__((aligned(4)));      /* questions, answers and labels of the shops */

/* ---- functions, by the file that defines them ---- */

/* shop/shop_scene.c */
void ShopScene_SetShop(u8 shopNumber);
void ShopScene_Task(void);

/* shop/shop_screens.c */
/* Each shop has _Init, _Main (one frame; not 0 = the player has left) and _Exit, which the tasks in shop_scene.c call */
void FarmShop_Init(struct Shop *shop);
void FarmShop_Exit(struct Shop *shop);
s32 FarmShop_Main(struct Shop *shop);
void GoodsShop_Init(struct Shop *shop);
void GoodsShop_Exit(struct Shop *shop);
s32 GoodsShop_Main(struct Shop *shop);
void ItemShop_Init(struct Shop *shop);
void ItemShop_Exit(struct Shop *shop);
s32 ItemShop_Main(struct Shop *shop);
void EquipShop_Init(struct Shop *shop);
void EquipShop_Exit(struct Shop *shop);
s32 EquipShop_Main(struct Shop *shop);

#endif
