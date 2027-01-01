/* The string comparisons without regard to case that CodeWarrior's C library adds to <string.h>.
 * Public code: pokebw2, lib/msl/src/extras_string.c, with the headers of the fossil-fighters project like the other files of the
 * C library. Changes:
 * - stricmp reads the characters as unsigned (ldrb at 02026B10 and 02026B28), as in pokeheartgold, msl_string_extras.c.
 * - strcasecmp (02026B70), a call of stricmp with the same two arguments, is added: the public file has the same function as
 *   strcmpi, but GameSpy's code calls this one strcasecmp (sb_serverlist.c, 020AFE80).
 * - declaration of __msl_strnicmp for strnicmp, which the ROM does not have. */
#include <ctype.h>
#include <string.h>

int __msl_strnicmp(const char *a, const char *b, int n);

// Compares the strings up to the terminator without regard to case. Returns -1, 0 or 1
int stricmp(const char *a, const char *b) {
    unsigned char c1, c2;

    for (;;) {
        c1 = tolower((unsigned char) *a++);
        c2 = tolower((unsigned char) *b++);
        if (c1 < c2) {
            return -1;
        }
        if (c1 > c2) {
            return 1;
        }
        if (c1 == 0) {
            return 0;
        }
    }
}

int strnicmp(const char *a, const char *b, int n) {
    return __msl_strnicmp(a, b, n);
}

int strcmpi(const char *a, const char *b) {
    return stricmp(a, b);
}

int strcasecmp(const char *a, const char *b) {
    return stricmp(a, b);
}
