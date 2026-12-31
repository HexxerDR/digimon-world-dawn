/* ov08, data only: the texts for combining two Digimon. Read by combine_scene_022857b4 through 0203D714: 02287BA8,
 * 02288448, 02288E80, 02289318, 0228A078, 0228AA34.
 * A file of its own is LIKELY, not proven. For it: ov13 0x022AA55C holds the same bytes, and the installed definition order of
 * combine_scene fits without this table; inside that file the table changes the places of its equal-size .bss variables (compiled as a
 * test). Against it: the size order would also allow it as the last table of that file, and with another definition order it
 * could fit there ; in the main program a text table does stand inside a file (arm9_02034438, 0x02101110).
 * .rodata 0x0228BF28-0x0228CB8C. Numbers generated from the ROM; the letters in the comments are a reading aid, {n} = letter not known.
 * No special flags. */
#include "types.h"
#include "shared/overlay_texts.h"

const CombineTexts g_0228BF28 = {
    /* 79 distances */
    {
        0x13c, 0x154, 0x194, 0x1d4, 0x216, 0x262, 0x2ac, 0x2f2, 0x33c, 0x388, 0x3c0, 0x3de, 0x46e, 0x4b2, 0x504, 0x580, 0x5d6,
        0x628, 0x67a, 0x6d4, 0x71a, 0x76c, 0x778, 0x78e, 0x79e, 0x7ba, 0x7c4, 0x7da, 0x7f2, 0x7fe, 0x806, 0x80c, 0x84e, 0x856,
        0x85c, 0x8b4, 0x90e, 0x964, 0x97a, 0x98e, 0x99c, 0x9b2, 0x9cc, 0x9d2, 0x9d8, 0x9e6, 0x9f2, 0x9fe, 0xa08, 0xa20, 0xa30,
        0xa3a, 0xa4e, 0xa5c, 0xa6c, 0xa7a, 0xa8c, 0xa98, 0xaa6, 0xabc, 0xad2, 0xae8, 0xafe, 0xb14, 0xb2a, 0xb40, 0xb56, 0xb6c,
        0xb82, 0xb98, 0xbaa, 0xbbc, 0xbd4, 0xbe8, 0xbfc, 0xc10, 0xc22, 0xc36, 0xc4c,
    },
    /* 1427 letters */
    {
        /* 0: Select Menu */
        50, 62, 69, 62, 60, 77, 0, 44, 62, 71, 78, 0xffff,
        /* 1: Convert Digimon using scan data */
        34, 72, 71, 79, 62, 75, 77, 0, 35, 66, 64, 66, 70, 72, 71, 0, 78, 76, 66, 71, 64, 0, 76, 60, 58, 71, 0, 61, 58, 77, 58,
        0xffff,
        /* 2: Digivolve or degenerate Digimon */
        35, 66, 64, 66, 79, 72, 69, 79, 62, 0, 72, 75, 0, 61, 62, 64, 62, 71, 62, 75, 58, 77, 62, 0, 35, 66, 64, 66, 70, 72, 71,
        0xffff,
        /* 3: DNA Digivolve or Armor Digivolve */
        35, 45, 32, 0, 35, 66, 64, 66, 79, 72, 69, 79, 62, 0, 72, 75, 0, 32, 75, 70, 72, 75, 0, 35, 66, 64, 66, 79, 72, 69, 79,
        62, 0xffff,
        /* 4: Select Digimon you want to digivolve  */
        50, 62, 69, 62, 60, 77, 0, 35, 66, 64, 66, 70, 72, 71, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 61, 66, 64, 66,
        79, 72, 69, 79, 62, 0, 0xffff,
        /* 5: Select Digimon to DNA digivolve with */
        50, 62, 69, 62, 60, 77, 0, 35, 66, 64, 66, 70, 72, 71, 0, 77, 72, 0, 35, 45, 32, 0, 61, 66, 64, 66, 79, 72, 69, 79, 62,
        0, 80, 66, 77, 65, 0xffff,
        /* 6: Digimon after being DNA digivolved */
        35, 66, 64, 66, 70, 72, 71, 0, 58, 63, 77, 62, 75, 0, 59, 62, 66, 71, 64, 0, 35, 45, 32, 0, 61, 66, 64, 66, 79, 72, 69,
        79, 62, 61, 0xffff,
        /* 7: Digimon after being armor digivolved */
        35, 66, 64, 66, 70, 72, 71, 0, 58, 63, 77, 62, 75, 0, 59, 62, 66, 71, 64, 0, 58, 75, 70, 72, 75, 0, 61, 66, 64, 66, 79,
        72, 69, 79, 62, 61, 0xffff,
        /* 8: Digimon after being armor degenerated */
        35, 66, 64, 66, 70, 72, 71, 0, 58, 63, 77, 62, 75, 0, 59, 62, 66, 71, 64, 0, 58, 75, 70, 72, 75, 0, 61, 62, 64, 62, 71,
        62, 75, 58, 77, 62, 61, 0xffff,
        /* 9: DNA Digivolve <fff0> {91} <fff1> into <fff2>? */
        35, 45, 32, 0, 35, 66, 64, 66, 79, 72, 69, 79, 62, 0, 0xfff0, 0, 91, 0, 0xfff1, 0, 66, 71, 77, 72, 0, 0xfff2, 20, 0xffff,
        /* 10: Select DigiEgg */
        50, 62, 69, 62, 60, 77, 0, 35, 66, 64, 66, 36, 64, 64, 0xffff,
        /* 11: Can't learn any new skills <fffd>Do you want to swap with an equipped skill? */
        34, 58, 71, 14, 77, 0, 69, 62, 58, 75, 71, 0, 58, 71, 82, 0, 71, 62, 80, 0, 76, 68, 66, 69, 69, 76, 0, 0xfffd, 35, 72, 0,
        82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 76, 80, 58, 73, 0, 80, 66, 77, 65, 0, 58, 71, 0, 62, 74, 78, 66, 73, 73, 62,
        61, 0, 76, 68, 66, 69, 69, 20, 0xffff,
        /* 12: Do you want to learn a new skill? */
        35, 72, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 69, 62, 58, 75, 71, 0, 58, 0, 71, 62, 80, 0, 76, 68, 66, 69, 69,
        20, 0xffff,
        /* 13: Do you want to abandon all these skills? */
        35, 72, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 58, 59, 58, 71, 61, 72, 71, 0, 58, 69, 69, 0, 77, 65, 62, 76, 62,
        0, 76, 68, 66, 69, 69, 76, 20, 0xffff,
        /* 14: You can't hold all the equipment<fffd>Would you like to sort them? */
        56, 72, 78, 0, 60, 58, 71, 14, 77, 0, 65, 72, 69, 61, 0, 58, 69, 69, 0, 77, 65, 62, 0, 62, 74, 78, 66, 73, 70, 62, 71,
        77, 0xfffd, 54, 72, 78, 69, 61, 0, 82, 72, 78, 0, 69, 66, 68, 62, 0, 77, 72, 0, 76, 72, 75, 77, 0, 77, 65, 62, 70, 20,
        0xffff,
        /* 15: Do you want to discard all this equipment? */
        35, 72, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 61, 66, 76, 60, 58, 75, 61, 0, 58, 69, 69, 0, 77, 65, 66, 76, 0,
        62, 74, 78, 66, 73, 70, 62, 71, 77, 20, 0xffff,
        /* 16: Proceed with discarding this equipment?  */
        47, 75, 72, 60, 62, 62, 61, 0, 80, 66, 77, 65, 0, 61, 66, 76, 60, 58, 75, 61, 66, 71, 64, 0, 77, 65, 66, 76, 0, 62, 74,
        78, 66, 73, 70, 62, 71, 77, 20, 0, 0xffff,
        /* 17: Select the equipment you want to receive */
        50, 62, 69, 62, 60, 77, 0, 77, 65, 62, 0, 62, 74, 78, 66, 73, 70, 62, 71, 77, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77,
        72, 0, 75, 62, 60, 62, 66, 79, 62, 0xffff,
        /* 18: Which equipment do you want to swap it with? */
        54, 65, 66, 60, 65, 0, 62, 74, 78, 66, 73, 70, 62, 71, 77, 0, 61, 72, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 76,
        80, 58, 73, 0, 66, 77, 0, 80, 66, 77, 65, 20, 0xffff,
        /* 19: Select the skill you want to learn */
        50, 62, 69, 62, 60, 77, 0, 77, 65, 62, 0, 76, 68, 66, 69, 69, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 69, 62, 58,
        75, 71, 0xffff,
        /* 20: Which skill do you want to swap it with? */
        54, 65, 66, 60, 65, 0, 76, 68, 66, 69, 69, 0, 61, 72, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 76, 80, 58, 73, 0,
        66, 77, 0, 80, 66, 77, 65, 20, 0xffff,
        /* 21: Sort  */
        50, 72, 75, 77, 0, 0xffff,
        /* 22: Don't sort */
        35, 72, 71, 14, 77, 0, 76, 72, 75, 77, 0xffff,
        /* 23: Discard */
        35, 66, 76, 60, 58, 75, 61, 0xffff,
        /* 24: Don't discard */
        35, 72, 71, 14, 77, 0, 61, 66, 76, 60, 58, 75, 61, 0xffff,
        /* 25: Swap */
        50, 80, 58, 73, 0xffff,
        /* 26: Don't swap */
        35, 72, 71, 14, 77, 0, 76, 80, 58, 73, 0xffff,
        /* 27: Don't learn */
        35, 72, 71, 14, 77, 0, 69, 62, 58, 75, 71, 0xffff,
        /* 28: Learn */
        43, 62, 58, 75, 71, 0xffff,
        /* 29: Yes */
        56, 62, 76, 0xffff,
        /* 30: No */
        45, 72, 0xffff,
        /* 31: Do you want to close<fffd>DigiLab PC? */
        35, 72, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 60, 69, 72, 76, 62, 0xfffd, 35, 66, 64, 66, 43, 58, 59, 0, 47,
        34, 20, 0xffff,
        /* 32: Yes */
        56, 62, 76, 0xffff,
        /* 33: No */
        45, 72, 0xffff,
        /* 34: Do you want to throw away<fffd>these farm goods? */
        35, 72, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0, 77, 65, 75, 72, 80, 0, 58, 80, 58, 82, 0xfffd, 77, 65, 62, 76,
        62, 0, 63, 58, 75, 70, 0, 64, 72, 72, 61, 76, 20, 0xffff,
        /* 35: Select the farm goods you would like to have */
        50, 62, 69, 62, 60, 77, 0, 77, 65, 62, 0, 63, 58, 75, 70, 0, 64, 72, 72, 61, 76, 0, 82, 72, 78, 0, 80, 72, 78, 69, 61, 0,
        69, 66, 68, 62, 0, 77, 72, 0, 65, 58, 79, 62, 0xffff,
        /* 36: Which farm goods do you want to swap with? */
        54, 65, 66, 60, 65, 0, 63, 58, 75, 70, 0, 64, 72, 72, 61, 76, 0, 61, 72, 0, 82, 72, 78, 0, 80, 58, 71, 77, 0, 77, 72, 0,
        76, 80, 58, 73, 0, 80, 66, 77, 65, 20, 0xffff,
        /* 37: Goods Rank */
        38, 72, 72, 61, 76, 0, 49, 58, 71, 68, 0xffff,
        /* 38: Data Size */
        35, 58, 77, 58, 0, 50, 66, 83, 62, 0xffff,
        /* 39: Effect */
        36, 63, 63, 62, 60, 77, 0xffff,
        /* 40: MAX Points */
        44, 32, 55, 0, 47, 72, 66, 71, 77, 76, 0xffff,
        /* 41: Training Pen */
        51, 75, 58, 66, 71, 66, 71, 64, 0, 47, 62, 71, 0xffff,
        /* 42: HP */
        39, 47, 0xffff,
        /* 43: MP */
        44, 47, 0xffff,
        /* 44: Dragon */
        35, 75, 58, 64, 72, 71, 0xffff,
        /* 45: Beast */
        33, 62, 58, 76, 77, 0xffff,
        /* 46: Aquan */
        32, 74, 78, 58, 71, 0xffff,
        /* 47: Bird */
        33, 66, 75, 61, 0xffff,
        /* 48: InsectPlant */
        40, 71, 76, 62, 60, 77, 47, 69, 58, 71, 77, 0xffff,
        /* 49: Machine */
        44, 58, 60, 65, 66, 71, 62, 0xffff,
        /* 50: Dark */
        35, 58, 75, 68, 0xffff,
        /* 51: Total EXP */
        51, 72, 77, 58, 69, 0, 36, 55, 47, 0xffff,
        /* 52: Attack */
        32, 77, 77, 58, 60, 68, 0xffff,
        /* 53: Defense */
        35, 62, 63, 62, 71, 76, 62, 0xffff,
        /* 54: Spirit */
        50, 73, 66, 75, 66, 77, 0xffff,
        /* 55: Aptitude */
        32, 73, 77, 66, 77, 78, 61, 62, 0xffff,
        /* 56: Speed */
        50, 73, 62, 62, 61, 0xffff,
        /* 57: Stress */
        50, 77, 75, 62, 76, 76, 0xffff,
        /* 58: Friendship */
        37, 75, 66, 62, 71, 61, 76, 65, 66, 73, 0xffff,
        /* 59: No setting */
        45, 72, 0, 76, 62, 77, 77, 66, 71, 64, 0xffff,
        /* 60: No setting */
        45, 72, 0, 76, 62, 77, 77, 66, 71, 64, 0xffff,
        /* 61: No setting */
        45, 72, 0, 76, 62, 77, 77, 66, 71, 64, 0xffff,
        /* 62: No setting */
        45, 72, 0, 76, 62, 77, 77, 66, 71, 64, 0xffff,
        /* 63: No setting */
        45, 72, 0, 76, 62, 77, 77, 66, 71, 64, 0xffff,
        /* 64: No setting */
        45, 72, 0, 76, 62, 77, 77, 66, 71, 64, 0xffff,
        /* 65: No setting */
        45, 72, 0, 76, 62, 77, 77, 66, 71, 64, 0xffff,
        /* 66: No setting */
        45, 72, 0, 76, 62, 77, 77, 66, 71, 64, 0xffff,
        /* 67: No setting */
        45, 72, 0, 76, 62, 77, 77, 66, 71, 64, 0xffff,
        /* 68: No setting */
        45, 72, 0, 76, 62, 77, 77, 66, 71, 64, 0xffff,
        /* 69: RES Fire */
        49, 36, 50, 0, 37, 66, 75, 62, 0xffff,
        /* 70: RES Wind */
        49, 36, 50, 0, 54, 66, 71, 61, 0xffff,
        /* 71: RES Thunder */
        49, 36, 50, 0, 51, 65, 78, 71, 61, 62, 75, 0xffff,
        /* 72: RES Water */
        49, 36, 50, 0, 54, 58, 77, 62, 75, 0xffff,
        /* 73: RES Steel */
        49, 36, 50, 0, 50, 77, 62, 62, 69, 0xffff,
        /* 74: RES Light */
        49, 36, 50, 0, 43, 66, 64, 65, 77, 0xffff,
        /* 75: RES Dark */
        49, 36, 50, 0, 35, 58, 75, 68, 0xffff,
        /* 76: RES Earth */
        49, 36, 50, 0, 36, 58, 75, 77, 65, 0xffff,
        /* 77: No setting */
        45, 72, 0, 76, 62, 77, 77, 66, 71, 64, 0xffff,
        /* 78: No setting */
        45, 72, 0, 76, 62, 77, 77, 66, 71, 64, 0xffff,
    },
};
