/* The texts of the four shop screens. Overlay 9, only data: .rodata 0x0228F19C-0x022907EC.
 *
 *   gGoodsNames   the names of the farm goods
 *   gShopTexts    everything else; TEXT_... in shop_screens.c are the numbers of its texts
 * Each table begins with the distances of its texts, counted in bytes from the start of the table; Text_Get reads them. The letters
 * are numbers of the game's font, 0xffff ends a text. The comments show what a text says, {n} = letter not known.
 *
 * That these tables are a file of their own is likely, not proven. For it: inside shop_screens.c they would move the start values of
 * its local arrays and its one-byte variables. Against it: with another order of definitions they could be the last tables of that
 * file, and digieggs.c in arm9 does have a text table inside. */

#include "types.h"
#include "shared/shop.h"

/* 0x0228F19C the names of the farm goods (Goods_GetNameNumber) */
const GoodsTexts gGoodsNames = {
    /* 86 distances */
    {
        0x158, 0x164, 0x17e, 0x192, 0x1aa, 0x1c0, 0x1d0, 0x1e0, 0x1f2, 0x20c, 0x21c, 0x230, 0x248, 0x25e, 0x274, 0x28e, 0x2a6,
        0x2c0, 0x2d2, 0x2e6, 0x2fc, 0x314, 0x32c, 0x334, 0x346, 0x354, 0x368, 0x380, 0x394, 0x3ac, 0x3ba, 0x3d2, 0x3e2, 0x3f6,
        0x406, 0x40e, 0x426, 0x43e, 0x44c, 0x460, 0x474, 0x48a, 0x4a2, 0x4ba, 0x4d0, 0x4ea, 0x4fc, 0x512, 0x522, 0x536, 0x54a,
        0x55e, 0x568, 0x57c, 0x594, 0x5ac, 0x5c6, 0x5da, 0x5ea, 0x5fe, 0x612, 0x624, 0x63c, 0x64c, 0x660, 0x674, 0x68e, 0x6a4,
        0x6b8, 0x6ce, 0x6de, 0x6f4, 0x70a, 0x726, 0x73e, 0x756, 0x76c, 0x782, 0x798, 0x7b2, 0x7c6, 0x7dc, 0x7f0, 0x808, 0x81e,
        0x834,
    },
    /* 885 letters */
    {
        /* 0: Scale */
        50, 60, 58, 69, 62, 0xffff,
        /* 1: Belt Machine */
        33, 62, 69, 77, 0, 44, 58, 60, 65, 66, 71, 62, 0xffff,
        /* 2: Treadmill */
        51, 75, 62, 58, 61, 70, 66, 69, 69, 0xffff,
        /* 3: CrystalBall */
        34, 75, 82, 76, 77, 58, 69, 33, 58, 69, 69, 0xffff,
        /* 4: TarotCards */
        51, 58, 75, 72, 77, 34, 58, 75, 61, 76, 0xffff,
        /* 5: Pyramid */
        47, 82, 75, 58, 70, 66, 61, 0xffff,
        /* 6: Bonfire */
        33, 72, 71, 63, 66, 75, 62, 0xffff,
        /* 7: Campfire */
        34, 58, 70, 73, 63, 66, 75, 62, 0xffff,
        /* 8: Miracle Fire */
        44, 66, 75, 58, 60, 69, 62, 0, 37, 66, 75, 62, 0xffff,
        /* 9: Sandbox */
        50, 58, 71, 61, 59, 72, 81, 0xffff,
        /* 10: Sandstorm */
        50, 58, 71, 61, 76, 77, 72, 75, 70, 0xffff,
        /* 11: SandTornado */
        50, 58, 71, 61, 51, 72, 75, 71, 58, 61, 72, 0xffff,
        /* 12: Water Fntn */
        54, 58, 77, 62, 75, 0, 37, 71, 77, 71, 0xffff,
        /* 13: Sprinklers */
        50, 73, 75, 66, 71, 68, 69, 62, 75, 76, 0xffff,
        /* 14: NiceFountain */
        45, 66, 60, 62, 37, 72, 78, 71, 77, 58, 66, 71, 0xffff,
        /* 15: Streetlight */
        50, 77, 75, 62, 62, 77, 69, 66, 64, 65, 77, 0xffff,
        /* 16: Night Lights */
        45, 66, 64, 65, 77, 0, 43, 66, 64, 65, 77, 76, 0xffff,
        /* 17: Fake Sun */
        37, 58, 68, 62, 0, 50, 78, 71, 0xffff,
        /* 18: Sat. Ant. */
        50, 58, 77, 18, 0, 32, 71, 77, 18, 0xffff,
        /* 19: Radio Ant. */
        49, 58, 61, 66, 72, 0, 32, 71, 77, 18, 0xffff,
        /* 20: Radio Tower */
        49, 58, 61, 66, 72, 0, 51, 72, 80, 62, 75, 0xffff,
        /* 21: Weathercock */
        54, 62, 58, 77, 65, 62, 75, 60, 72, 60, 68, 0xffff,
        /* 22: Fan */
        37, 58, 71, 0xffff,
        /* 23: Windmill */
        54, 66, 71, 61, 70, 66, 69, 69, 0xffff,
        /* 24: Church */
        34, 65, 78, 75, 60, 65, 0xffff,
        /* 25: Cathedral */
        34, 58, 77, 65, 62, 61, 75, 58, 69, 0xffff,
        /* 26: Holy Temple */
        39, 72, 69, 82, 0, 51, 62, 70, 73, 69, 62, 0xffff,
        /* 27: Graveyard */
        38, 75, 58, 79, 62, 82, 58, 75, 61, 0xffff,
        /* 28: Spook House */
        50, 73, 72, 72, 68, 0, 39, 72, 78, 76, 62, 0xffff,
        /* 29: Castle */
        34, 58, 76, 77, 69, 62, 0xffff,
        /* 30: MiniCrystal */
        44, 66, 71, 66, 34, 75, 82, 76, 77, 58, 69, 0xffff,
        /* 31: Crystal */
        34, 75, 82, 76, 77, 58, 69, 0xffff,
        /* 32: G. Statue */
        38, 18, 0, 50, 77, 58, 77, 78, 62, 0xffff,
        /* 33: Sandbag */
        50, 58, 71, 61, 59, 58, 64, 0xffff,
        /* 34: Log */
        43, 72, 64, 0xffff,
        /* 35: Big Boulder */
        33, 66, 64, 0, 33, 72, 78, 69, 61, 62, 75, 0xffff,
        /* 36: AutoPuncher */
        32, 78, 77, 72, 47, 78, 71, 60, 65, 62, 75, 0xffff,
        /* 37: Cannon */
        34, 58, 71, 71, 72, 71, 0xffff,
        /* 38: Iron Ball */
        40, 75, 72, 71, 0, 33, 58, 69, 69, 0xffff,
        /* 39: Bookshelf */
        33, 72, 72, 68, 76, 65, 62, 69, 63, 0xffff,
        /* 40: Study Desk */
        50, 77, 78, 61, 82, 0, 35, 62, 76, 68, 0xffff,
        /* 41: Mag. Square */
        44, 58, 64, 18, 0, 50, 74, 78, 58, 75, 62, 0xffff,
        /* 42: SideStepper */
        50, 66, 61, 62, 50, 77, 62, 73, 73, 62, 75, 0xffff,
        /* 43: Trampoline */
        51, 75, 58, 70, 73, 72, 69, 66, 71, 62, 0xffff,
        /* 44: RunningWheel */
        49, 78, 71, 71, 66, 71, 64, 54, 65, 62, 62, 69, 0xffff,
        /* 45: Keychain */
        42, 62, 82, 60, 65, 58, 66, 71, 0xffff,
        /* 46: Cell Phone */
        34, 62, 69, 69, 0, 47, 65, 72, 71, 62, 0xffff,
        /* 47: DigiCam */
        35, 66, 64, 66, 34, 58, 70, 0xffff,
        /* 48: Fire Road */
        37, 66, 75, 62, 0, 49, 72, 58, 61, 0xffff,
        /* 49: Fire Ring */
        37, 66, 75, 62, 0, 49, 66, 71, 64, 0xffff,
        /* 50: Fireworks */
        37, 66, 75, 62, 80, 72, 75, 68, 76, 0xffff,
        /* 51: Ball */
        33, 58, 69, 69, 0xffff,
        /* 52: Tightrope */
        51, 66, 64, 65, 77, 75, 72, 73, 62, 0xffff,
        /* 53: Circus Tent */
        34, 66, 75, 60, 78, 76, 0, 51, 62, 71, 77, 0xffff,
        /* 54: Mini Shower */
        44, 66, 71, 66, 0, 50, 65, 72, 80, 62, 75, 0xffff,
        /* 55: Fishing Hole */
        37, 66, 76, 65, 66, 71, 64, 0, 39, 72, 69, 62, 0xffff,
        /* 56: Waterfall */
        54, 58, 77, 62, 75, 63, 58, 69, 69, 0xffff,
        /* 57: Flowers */
        37, 69, 72, 80, 62, 75, 76, 0xffff,
        /* 58: Yummy Sap */
        56, 78, 70, 70, 82, 0, 50, 58, 73, 0xffff,
        /* 59: Treehouse */
        51, 75, 62, 62, 65, 72, 78, 76, 62, 0xffff,
        /* 60: Computer */
        34, 72, 70, 73, 78, 77, 62, 75, 0xffff,
        /* 61: Solar Panel */
        50, 72, 69, 58, 75, 0, 47, 58, 71, 62, 69, 0xffff,
        /* 62: Pinball */
        47, 66, 71, 59, 58, 69, 69, 0xffff,
        /* 63: Birdhouse */
        33, 66, 75, 61, 65, 72, 78, 76, 62, 0xffff,
        /* 64: High Jump */
        39, 66, 64, 65, 0, 41, 78, 70, 73, 0xffff,
        /* 65: Diving Board */
        35, 66, 79, 66, 71, 64, 0, 33, 72, 58, 75, 61, 0xffff,
        /* 66: Phonograph */
        47, 65, 72, 71, 72, 64, 75, 58, 73, 65, 0xffff,
        /* 67: Holy Bell */
        39, 72, 69, 82, 0, 33, 62, 69, 69, 0xffff,
        /* 68: Stonehenge */
        50, 77, 72, 71, 62, 65, 62, 71, 64, 62, 0xffff,
        /* 69: Odd Pot */
        46, 61, 61, 0, 47, 72, 77, 0xffff,
        /* 70: Cursed Box */
        34, 78, 75, 76, 62, 61, 0, 33, 72, 81, 0xffff,
        /* 71: Dark Tower */
        35, 58, 75, 68, 0, 51, 72, 80, 62, 75, 0xffff,
        /* 72: Digimonopedia */
        35, 66, 64, 66, 70, 72, 71, 72, 73, 62, 61, 66, 58, 0xffff,
        /* 73: Holy Spring */
        39, 72, 69, 82, 0, 50, 73, 75, 66, 71, 64, 0xffff,
        /* 74: Digimon Lab */
        35, 66, 64, 66, 70, 72, 71, 0, 43, 58, 59, 0xffff,
        /* 75: Tiny Field */
        51, 66, 71, 82, 0, 37, 66, 62, 69, 61, 0xffff,
        /* 76: Strawberry */
        50, 77, 75, 58, 80, 59, 62, 75, 75, 82, 0xffff,
        /* 77: Fruit Tree */
        37, 75, 78, 66, 77, 0, 51, 75, 62, 62, 0xffff,
        /* 78: Digimon Bond */
        35, 66, 64, 66, 70, 72, 71, 0, 33, 72, 71, 61, 0xffff,
        /* 79: Gratitude */
        38, 75, 58, 77, 66, 77, 78, 61, 62, 0xffff,
        /* 80: Small Find */
        50, 70, 58, 69, 69, 0, 37, 66, 71, 61, 0xffff,
        /* 81: Nice Find */
        45, 66, 60, 62, 0, 37, 66, 71, 61, 0xffff,
        /* 82: Treas. Find */
        51, 75, 62, 58, 76, 18, 0, 37, 66, 71, 61, 0xffff,
        /* 83: Food Alarm */
        37, 72, 72, 61, 0, 32, 69, 58, 75, 70, 0xffff,
        /* 84: Discontent */
        35, 66, 76, 60, 72, 71, 77, 62, 71, 77, 0xffff,
        /* 85: Anger{19} */
        32, 71, 64, 62, 75, 19, 0xffff,
    },
};

/* 0x0228F9E0 */
const ShopTexts gShopTexts = {
    /* 114 distances */
    {
        0x1c8, 0x1fe, 0x242, 0x270, 0x2b6, 0x2fc, 0x338, 0x374, 0x3b0, 0x3ee, 0x42c, 0x46c, 0x486, 0x48e, 0x494, 0x4b0, 0x4b8,
        0x4be, 0x504, 0x556, 0x58e, 0x5c6, 0x5f6, 0x638, 0x640, 0x64e, 0x658, 0x660, 0x66a, 0x67a, 0x686, 0x69c, 0x6b0, 0x6c2,
        0x6d8, 0x6e0, 0x6f0, 0x6f4, 0x6f8, 0x6fc, 0x702, 0x70a, 0x710, 0x71a, 0x726, 0x742, 0x760, 0x77c, 0x7b2, 0x7ba, 0x7c0,
        0x7fc, 0x810, 0x84c, 0x88e, 0x8a8, 0x8c8, 0x8ea, 0x92e, 0x97e, 0x994, 0x9a6, 0x9e6, 0xa4c, 0xab0, 0xb0c, 0xb16, 0xb20,
        0xb2e, 0xb3a, 0xb44, 0xb54, 0xb60, 0xb78, 0xb90, 0xbc2, 0xbfc, 0xc10, 0xc24, 0xc32, 0xc48, 0xc60, 0xc66, 0xc6c, 0xc74,
        0xc7a, 0xc80, 0xc8e, 0xc9e, 0xcac, 0xcbe, 0xcca, 0xce0, 0xcec, 0xcf6, 0xd00, 0xd0c, 0xd16, 0xd22, 0xd2e, 0xd3e, 0xd52,
        0xd5c, 0xd66, 0xd74, 0xd80, 0xd8a, 0xd9a, 0xda6, 0xdbe, 0xdce, 0xde0, 0xde8, 0xdf8,
    },
    /* 1569 letters */
    {
        /* 0: What would<fffd>you like to<fffd>do? */
        54, 65, 58, 77, 0, 80, 72, 78, 69, 61, 0xfffd, 82, 72, 78, 0, 69, 66, 68, 62, 0, 77, 72, 0xfffd, 61, 72, 20, 0xffff,
        /* 1: Select the <fffd>item you <fffd>want to buy */
        50, 62, 69, 62, 60, 77, 0, 77, 65, 62, 0, 0xfffd, 66, 77, 62, 70, 0, 82, 72, 78, 0, 0xfffd, 80, 58, 71, 77, 0, 77, 72, 0,
        59, 78, 82, 0xffff,
        /* 2: How many <fffd>do you<fffd>want? */
        39, 72, 80, 0, 70, 58, 71, 82, 0, 0xfffd, 61, 72, 0, 82, 72, 78, 0xfffd, 80, 58, 71, 77, 20, 0xffff,
        /* 3: Select the <fffd>item you <fffd>want to sell */
        50, 62, 69, 62, 60, 77, 0, 77, 65, 62, 0, 0xfffd, 66, 77, 62, 70, 0, 82, 72, 78, 0, 0xfffd, 80, 58, 71, 77, 0, 77, 72, 0,
        76, 62, 69, 69, 0xffff,
        /* 4: How many <fffd>would you <fffd>like to sell? */
        39, 72, 80, 0, 70, 58, 71, 82, 0, 0xfffd, 80, 72, 78, 69, 61, 0, 82, 72, 78, 0, 0xfffd, 69, 66, 68, 62, 0, 77, 72, 0, 76,
        62, 69, 69, 20, 0xffff,
        /* 5: Select the <fffd>equipment <fffd>to buy */
        50, 62, 69, 62, 60, 77, 0, 77, 65, 62, 0, 0xfffd, 62, 74, 78, 66, 73, 70, 62, 71, 77, 0, 0xfffd, 77, 72, 0, 59, 78, 82,
        0xffff,
        /* 6: Select the <fffd>equipment<fffd>to sell */
        50, 62, 69, 62, 60, 77, 0, 77, 65, 62, 0, 0xfffd, 62, 74, 78, 66, 73, 70, 62, 71, 77, 0xfffd, 77, 72, 0, 76, 62, 69, 69,
        0xffff,
        /* 7: Select the <fffd>farm goods<fffd>to buy */
        50, 62, 69, 62, 60, 77, 0, 77, 65, 62, 0, 0xfffd, 63, 58, 75, 70, 0, 64, 72, 72, 61, 76, 0xfffd, 77, 72, 0, 59, 78, 82,
        0xffff,
        /* 8: Select the<fffd>farm goods <fffd>to sell */
        50, 62, 69, 62, 60, 77, 0, 77, 65, 62, 0xfffd, 63, 58, 75, 70, 0, 64, 72, 72, 61, 76, 0, 0xfffd, 77, 72, 0, 76, 62, 69,
        69, 0xffff,
        /* 9: How many <fff0><fffd>do you want to buy? */
        39, 72, 80, 0, 70, 58, 71, 82, 0, 0xfff0, 0xfffd, 61, 72, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 59, 78, 82, 20,
        0xffff,
        /* 10: How many <fff0><fffd>do you want to sell? */
        39, 72, 80, 0, 70, 58, 71, 82, 0, 0xfff0, 0xfffd, 61, 72, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 76, 62, 69, 69,
        20, 0xffff,
        /* 11: Buy <fff0> for<fffd><fff1>? */
        33, 78, 82, 0, 0xfff0, 0, 63, 72, 75, 0xfffd, 0xfff1, 20, 0xffff,
        /* 12: Yes */
        56, 62, 76, 0xffff,
        /* 13: No */
        45, 72, 0xffff,
        /* 14: Sell <fff0> for<fffd><fff1>? */
        50, 62, 69, 69, 0, 0xfff0, 0, 63, 72, 75, 0xfffd, 0xfff1, 20, 0xffff,
        /* 15: Yes */
        56, 62, 76, 0xffff,
        /* 16: No */
        45, 72, 0xffff,
        /* 17: You can't own anymore Farm Islands */
        56, 72, 78, 0, 60, 58, 71, 14, 77, 0, 72, 80, 71, 0, 58, 71, 82, 70, 72, 75, 62, 0, 37, 58, 75, 70, 0, 40, 76, 69, 58,
        71, 61, 76, 0xffff,
        /* 18: Do you want to buy a<fffd>Basic Island for <fff0>? */
        35, 72, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 59, 78, 82, 0, 58, 0xfffd, 33, 58, 76, 66, 60, 0, 40, 76, 69, 58,
        71, 61, 0, 63, 72, 75, 0, 0xfff0, 20, 0xffff,
        /* 19: You don't have enough money */
        56, 72, 78, 0, 61, 72, 71, 14, 77, 0, 65, 58, 79, 62, 0, 62, 71, 72, 78, 64, 65, 0, 70, 72, 71, 62, 82, 0xffff,
        /* 20: You bought one Basic Island */
        56, 72, 78, 0, 59, 72, 78, 64, 65, 77, 0, 72, 71, 62, 0, 33, 58, 76, 66, 60, 0, 40, 76, 69, 58, 71, 61, 0xffff,
        /* 21: There is no Farm Island */
        51, 65, 62, 75, 62, 0, 66, 76, 0, 71, 72, 0, 37, 58, 75, 70, 0, 40, 76, 69, 58, 71, 61, 0xffff,
        /* 22: You need <fff0> to buy a<fffd>Basic Island */
        56, 72, 78, 0, 71, 62, 62, 61, 0, 0xfff0, 0, 77, 72, 0, 59, 78, 82, 0, 58, 0xfffd, 33, 58, 76, 66, 60, 0, 40, 76, 69, 58,
        71, 61, 0xffff,
        /* 23: Buy */
        33, 78, 82, 0xffff,
        /* 24: Modify */
        44, 72, 61, 66, 63, 82, 0xffff,
        /* 25: Quit */
        48, 78, 66, 77, 0xffff,
        /* 26: Buy */
        33, 78, 82, 0xffff,
        /* 27: Sell */
        50, 62, 69, 69, 0xffff,
        /* 28: Digimon */
        35, 66, 64, 66, 70, 72, 71, 0xffff,
        /* 29: Goods */
        38, 72, 72, 61, 76, 0xffff,
        /* 30: Terrain Bd */
        51, 62, 75, 75, 58, 66, 71, 0, 33, 61, 0xffff,
        /* 31: BGM Board */
        33, 38, 44, 0, 33, 72, 58, 75, 61, 0xffff,
        /* 32: DigiFood */
        35, 66, 64, 66, 37, 72, 72, 61, 0xffff,
        /* 33: Growth Rte */
        38, 75, 72, 80, 77, 65, 0, 49, 77, 62, 0xffff,
        /* 34: EXP */
        36, 55, 47, 0xffff,
        /* 35: {105} owned */
        105, 0, 72, 80, 71, 62, 61, 0xffff,
        /* 36: <fff0> */
        0xfff0, 0xffff,
        /* 37: <fff0> */
        0xfff0, 0xffff,
        /* 38: <fff0> */
        0xfff0, 0xffff,
        /* 39: In */
        40, 71, 0xffff,
        /* 40: Out */
        46, 78, 77, 0xffff,
        /* 41: <fff0>{12} */
        0xfff0, 12, 0xffff,
        /* 42: <fff0>EXP */
        0xfff0, 36, 55, 47, 0xffff,
        /* 43: Money */
        44, 72, 71, 62, 82, 0xffff,
        /* 44: Buy BGM Board */
        33, 78, 82, 0, 33, 38, 44, 0, 33, 72, 58, 75, 61, 0xffff,
        /* 45: Buy Terrain Bd */
        33, 78, 82, 0, 51, 62, 75, 75, 58, 66, 71, 0, 33, 61, 0xffff,
        /* 46: DPU Expansion */
        35, 47, 52, 0, 36, 81, 73, 58, 71, 76, 66, 72, 71, 0xffff,
        /* 47: Do you want to expand DPU? */
        35, 72, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 62, 81, 73, 58, 71, 61, 0, 35, 47, 52, 20, 0xffff,
        /* 48: Yes */
        56, 62, 76, 0xffff,
        /* 49: No */
        45, 72, 0xffff,
        /* 50: Do you want to expand memory? */
        35, 72, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 62, 81, 73, 58, 71, 61, 0, 70, 62, 70, 72, 75, 82, 20, 0xffff,
        /* 51: Spec is <fff0> */
        50, 73, 62, 60, 0, 66, 76, 0, 0xfff0, 0xffff,
        /* 52: DPU is currently unexpandable */
        35, 47, 52, 0, 66, 76, 0, 60, 78, 75, 75, 62, 71, 77, 69, 82, 0, 78, 71, 62, 81, 73, 58, 71, 61, 58, 59, 69, 62, 0xffff,
        /* 53: Memory is currently unexpandable */
        44, 62, 70, 72, 75, 82, 0, 66, 76, 0, 60, 78, 75, 75, 62, 71, 77, 69, 82, 0, 78, 71, 62, 81, 73, 58, 71, 61, 58, 59, 69,
        62, 0xffff,
        /* 54: DPU expanded */
        35, 47, 52, 0, 62, 81, 73, 58, 71, 61, 62, 61, 0xffff,
        /* 55: Memory expanded */
        44, 62, 70, 72, 75, 82, 0, 62, 81, 73, 58, 71, 61, 62, 61, 0xffff,
        /* 56: Memory expansion */
        44, 62, 70, 72, 75, 82, 0, 62, 81, 73, 58, 71, 76, 66, 72, 71, 0xffff,
        /* 57: Do you want to buy<fffd>BGM board "<fff0>"? */
        35, 72, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 59, 78, 82, 0xfffd, 33, 38, 44, 0, 59, 72, 58, 75, 61, 0, 15,
        0xfff0, 15, 20, 0xffff,
        /* 58: Do you want to buy a<fffd>Terrain board "<fff0>"? */
        35, 72, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 59, 78, 82, 0, 58, 0xfffd, 51, 62, 75, 75, 58, 66, 71, 0, 59, 72,
        58, 75, 61, 0, 15, 0xfff0, 15, 20, 0xffff,
        /* 59: Bought "<fff0>" */
        33, 72, 78, 64, 65, 77, 0, 15, 0xfff0, 15, 0xffff,
        /* 60: Sold "<fff0>" */
        50, 72, 69, 61, 0, 15, 0xfff0, 15, 0xffff,
        /* 61: You don't have anything to sell */
        56, 72, 78, 0, 61, 72, 71, 14, 77, 0, 65, 58, 79, 62, 0, 58, 71, 82, 77, 65, 66, 71, 64, 0, 77, 72, 0, 76, 62, 69, 69,
        0xffff,
        /* 62: You have too many Farm Goods<fffd>You can't buy anymore */
        56, 72, 78, 0, 65, 58, 79, 62, 0, 77, 72, 72, 0, 70, 58, 71, 82, 0, 37, 58, 75, 70, 0, 38, 72, 72, 61, 76, 0xfffd, 56,
        72, 78, 0, 60, 58, 71, 14, 77, 0, 59, 78, 82, 0, 58, 71, 82, 70, 72, 75, 62, 0xffff,
        /* 63: You have too much equipment<fffd>You can't buy anymore */
        56, 72, 78, 0, 65, 58, 79, 62, 0, 77, 72, 72, 0, 70, 78, 60, 65, 0, 62, 74, 78, 66, 73, 70, 62, 71, 77, 0xfffd, 56, 72,
        78, 0, 60, 58, 71, 14, 77, 0, 59, 78, 82, 0, 58, 71, 82, 70, 72, 75, 62, 0xffff,
        /* 64: You have too many items<fffd>You can't buy anymore */
        56, 72, 78, 0, 65, 58, 79, 62, 0, 77, 72, 72, 0, 70, 58, 71, 82, 0, 66, 77, 62, 70, 76, 0xfffd, 56, 72, 78, 0, 60, 58,
        71, 14, 77, 0, 59, 78, 82, 0, 58, 71, 82, 70, 72, 75, 62, 0xffff,
        /* 65: Holy */
        39, 72, 69, 82, 0xffff,
        /* 66: Dark */
        35, 58, 75, 68, 0xffff,
        /* 67: Dragon */
        35, 75, 58, 64, 72, 71, 0xffff,
        /* 68: Beast */
        33, 62, 58, 76, 77, 0xffff,
        /* 69: Bird */
        33, 66, 75, 61, 0xffff,
        /* 70: Machine */
        44, 58, 60, 65, 66, 71, 62, 0xffff,
        /* 71: Aquan */
        32, 74, 78, 58, 71, 0xffff,
        /* 72: InsectPlant */
        40, 71, 76, 62, 60, 77, 47, 69, 58, 71, 77, 0xffff,
        /* 73: All Species */
        32, 69, 69, 0, 50, 73, 62, 60, 66, 62, 76, 0xffff,
        /* 74: Capacity of <fffd>BGM board<fffd><fff0> */
        34, 58, 73, 58, 60, 66, 77, 82, 0, 72, 63, 0, 0xfffd, 33, 38, 44, 0, 59, 72, 58, 75, 61, 0xfffd, 0xfff0, 0xffff,
        /* 75: Capacity of <fffd>Terrain board<fffd><fff0> */
        34, 58, 73, 58, 60, 66, 77, 82, 0, 72, 63, 0, 0xfffd, 51, 62, 75, 75, 58, 66, 71, 0, 59, 72, 58, 75, 61, 0xfffd, 0xfff0,
        0xffff,
        /* 76: GoodsRank */
        38, 72, 72, 61, 76, 49, 58, 71, 68, 0xffff,
        /* 77: Data Size */
        35, 58, 77, 58, 0, 50, 66, 83, 62, 0xffff,
        /* 78: Effect */
        36, 63, 63, 62, 60, 77, 0xffff,
        /* 79: Max points */
        44, 58, 81, 0, 73, 72, 66, 71, 77, 76, 0xffff,
        /* 80: TrainingPen */
        51, 75, 58, 66, 71, 66, 71, 64, 47, 62, 71, 0xffff,
        /* 81: OK */
        46, 42, 0xffff,
        /* 82: NG */
        45, 38, 0xffff,
        /* 83: N/A */
        45, 11, 32, 0xffff,
        /* 84: HP */
        39, 47, 0xffff,
        /* 85: MP */
        44, 47, 0xffff,
        /* 86: Attack */
        32, 77, 77, 58, 60, 68, 0xffff,
        /* 87: Defense */
        35, 62, 63, 62, 71, 76, 62, 0xffff,
        /* 88: Spirit */
        50, 73, 66, 75, 66, 77, 0xffff,
        /* 89: Aptitude */
        32, 73, 77, 66, 77, 78, 61, 62, 0xffff,
        /* 90: Speed */
        50, 73, 62, 62, 61, 0xffff,
        /* 91: Friendship */
        37, 75, 66, 62, 71, 61, 76, 65, 66, 73, 0xffff,
        /* 92: Light */
        43, 66, 64, 65, 77, 0xffff,
        /* 93: Dark */
        35, 58, 75, 68, 0xffff,
        /* 94: Fire */
        37, 66, 75, 62, 0xffff,
        /* 95: Earth */
        36, 58, 75, 77, 65, 0xffff,
        /* 96: Wind */
        54, 66, 71, 61, 0xffff,
        /* 97: Steel */
        50, 77, 62, 62, 69, 0xffff,
        /* 98: Water */
        54, 58, 77, 62, 75, 0xffff,
        /* 99: Thunder */
        51, 65, 78, 71, 61, 62, 75, 0xffff,
        /* 100: All Types */
        32, 69, 69, 0, 51, 82, 73, 62, 76, 0xffff,
        /* 101: Holy */
        39, 72, 69, 82, 0xffff,
        /* 102: Dark */
        35, 58, 75, 68, 0xffff,
        /* 103: Dragon */
        35, 75, 58, 64, 72, 71, 0xffff,
        /* 104: Beast */
        33, 62, 58, 76, 77, 0xffff,
        /* 105: Bird */
        33, 66, 75, 61, 0xffff,
        /* 106: Machine */
        44, 58, 60, 65, 66, 71, 62, 0xffff,
        /* 107: Aquan */
        32, 74, 78, 58, 71, 0xffff,
        /* 108: InsectPlant */
        40, 71, 76, 62, 60, 77, 47, 69, 58, 71, 77, 0xffff,
        /* 109: Ttl Exp */
        51, 77, 69, 0, 36, 81, 73, 0xffff,
        /* 110: DigiFood */
        35, 66, 64, 66, 37, 72, 72, 61, 0xffff,
        /* 111: BIT */
        33, 40, 51, 0xffff,
        /* 112: Warning */
        54, 58, 75, 71, 66, 71, 64, 0xffff,
        /* 113: End Code */
        36, 71, 61, 0, 34, 72, 61, 62, 0xffff,
    },
};
