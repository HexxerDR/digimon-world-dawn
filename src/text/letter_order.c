/* arm9 .rodata 0x0211803C-0x02118108, data only: the order of the letters, one number per character code.
 * 020CCF04 (farm_terrains.c) compares two texts with it: the character with the smaller number comes first.
 * It is a file of its own because of its place in the ROM. The compiler sorts such tables by size: in texts.c it would fall between
 * the ones of 112 and 588 bytes, not behind the last one (22180), and in script_commands.c it would land behind the small ones. */
#include "types.h"
#include "shared/text.h"

/* 0x0211803C Place of each letter (LETTER_...) in the order: A, a, B, b, ... */
const u16 gLetterOrder[0x66] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
    16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 103,
    31, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57, 59, 61,
    63, 65, 67, 69, 71, 73, 75, 77, 79, 81, 32, 34, 36, 38, 40, 42,
    44, 46, 48, 50, 52, 54, 56, 58, 60, 62, 64, 66, 68, 70, 72, 74,
    76, 78, 80, 82, 88, 91, 92, 93, 94, 86, 101, 102, 95, 96, 97, 98,
    99, 100, 83, 84, 85, 0,
};
