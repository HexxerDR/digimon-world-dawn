/* ARM9, data only: the order of the letters, one number per character code.
 * 020CCF04 (arm9_020ccee8) compares two texts with it: the character with the smaller number comes first.
 * A file of its own: another file reads it, so it stands outside of the functions, and there the compiler sorts by size. In
 * arm9_0203bfa8 it would fall between the 112 and the 588 bytes, not behind the last table (22180); defined in front of the 4 and 16
 * bytes of arm9_0203e12c it lands behind them (compiled as a test, ). Contents generated from the ROM as numbers.
 * .rodata 0x0211803C-0x02118108. No special flags. */
#include "types.h"
#include "shared/globals_h.h"

const u16 g_0211803C[0x66] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
    16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 103,
    31, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57, 59, 61,
    63, 65, 67, 69, 71, 73, 75, 77, 79, 81, 32, 34, 36, 38, 40, 42,
    44, 46, 48, 50, 52, 54, 56, 58, 60, 62, 64, 66, 68, 70, 72, 74,
    76, 78, 80, 82, 88, 91, 92, 93, 94, 86, 101, 102, 95, 96, 97, 98,
    99, 100, 83, 84, 85, 0,
};
