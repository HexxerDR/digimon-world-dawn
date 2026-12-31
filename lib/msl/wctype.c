/* The character tables behind <wctype.h> (wctype.c of CodeWarrior's C library), data only: for each wide character below 128 its
 * small letter (020EEBF4), its classes (020EECF4) and its capital letter (020EEDF4).
 * Our own C, written like arm9_data_020ee9bc.c (ctype.c). No public C has these tables; the pokediamond and pokeheartgold
 * projects have them as assembly with these names (MSL_Common_wctype.s). With -ipa file the compiler puts the second of three
 * such tables in front of the first, here as in ctype.c. */
#include <wctype.h>

/* the classes of the characters, named by the groups they make up */
#define CNTRL       __msl_cntrl
#define SPACE_CNTRL (__msl_space | __msl_cntrl)
#define BLANK_CNTRL (__msl_space | __msl_blank | __msl_cntrl)
#define BLANK_PRINT (__msl_space | __msl_blank | __msl_print)
#define PUNCT       (__msl_punct | __msl_print | __msl_graph)
#define DIGIT       (__msl_xdigit | __msl_digit | __msl_print | __msl_graph)
#define XUPPER      (__msl_xdigit | __msl_upper | __msl_alpha | __msl_print | __msl_graph)
#define UPPER       (__msl_upper | __msl_alpha | __msl_print | __msl_graph)
#define XLOWER      (__msl_xdigit | __msl_lower | __msl_alpha | __msl_print | __msl_graph)
#define LOWER       (__msl_lower | __msl_alpha | __msl_print | __msl_graph)

const unsigned short __wctype_mapC[__msl_cmap_size] = {
    /* 0x00 */ CNTRL,       CNTRL,       CNTRL,       CNTRL,       CNTRL,       CNTRL,       CNTRL,  CNTRL,
    /* 0x08 */ CNTRL,       BLANK_CNTRL, SPACE_CNTRL, SPACE_CNTRL, SPACE_CNTRL, SPACE_CNTRL, CNTRL,  CNTRL,
    /* 0x10 */ CNTRL,       CNTRL,       CNTRL,       CNTRL,       CNTRL,       CNTRL,       CNTRL,  CNTRL,
    /* 0x18 */ CNTRL,       CNTRL,       CNTRL,       CNTRL,       CNTRL,       CNTRL,       CNTRL,  CNTRL,
    /* ' '  */ BLANK_PRINT, PUNCT,       PUNCT,       PUNCT,       PUNCT,       PUNCT,       PUNCT,  PUNCT,
    /* '('  */ PUNCT,       PUNCT,       PUNCT,       PUNCT,       PUNCT,       PUNCT,       PUNCT,  PUNCT,
    /* '0'  */ DIGIT,       DIGIT,       DIGIT,       DIGIT,       DIGIT,       DIGIT,       DIGIT,  DIGIT,
    /* '8'  */ DIGIT,       DIGIT,       PUNCT,       PUNCT,       PUNCT,       PUNCT,       PUNCT,  PUNCT,
    /* '@'  */ PUNCT,       XUPPER,      XUPPER,      XUPPER,      XUPPER,      XUPPER,      XUPPER, UPPER,
    /* 'H'  */ UPPER,       UPPER,       UPPER,       UPPER,       UPPER,       UPPER,       UPPER,  UPPER,
    /* 'P'  */ UPPER,       UPPER,       UPPER,       UPPER,       UPPER,       UPPER,       UPPER,  UPPER,
    /* 'X'  */ UPPER,       UPPER,       UPPER,       PUNCT,       PUNCT,       PUNCT,       PUNCT,  PUNCT,
    /* '`'  */ PUNCT,       XLOWER,      XLOWER,      XLOWER,      XLOWER,      XLOWER,      XLOWER, LOWER,
    /* 'h'  */ LOWER,       LOWER,       LOWER,       LOWER,       LOWER,       LOWER,       LOWER,  LOWER,
    /* 'p'  */ LOWER,       LOWER,       LOWER,       LOWER,       LOWER,       LOWER,       LOWER,  LOWER,
    /* 'x'  */ LOWER,       LOWER,       LOWER,       PUNCT,       PUNCT,       PUNCT,       PUNCT,  CNTRL,
};

const wchar_t __wlower_mapC[__msl_cmap_size] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,  0x0A, 0x0B, 0x0C,  0x0D, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19,  0x1A, 0x1B, 0x1C,  0x1D, 0x1E, 0x1F,
    L' ', L'!', L'"', L'#', L'$', L'%', L'&', L'\'', L'(', L')', L'*', L'+', L',',  L'-', L'.', L'/',
    L'0', L'1', L'2', L'3', L'4', L'5', L'6', L'7', L'8', L'9',  L':', L';', L'<',  L'=', L'>', L'?',
    L'@', L'a', L'b', L'c', L'd', L'e', L'f', L'g', L'h', L'i',  L'j', L'k', L'l',  L'm', L'n', L'o',
    L'p', L'q', L'r', L's', L't', L'u', L'v', L'w', L'x', L'y',  L'z', L'[', L'\\', L']', L'^', L'_',
    L'`', L'a', L'b', L'c', L'd', L'e', L'f', L'g', L'h', L'i',  L'j', L'k', L'l',  L'm', L'n', L'o',
    L'p', L'q', L'r', L's', L't', L'u', L'v', L'w', L'x', L'y',  L'z', L'{', L'|',  L'}', L'~', 0x7F,
};

const wchar_t __wupper_mapC[__msl_cmap_size] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,  0x0A, 0x0B, 0x0C,  0x0D, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19,  0x1A, 0x1B, 0x1C,  0x1D, 0x1E, 0x1F,
    L' ', L'!', L'"', L'#', L'$', L'%', L'&', L'\'', L'(', L')', L'*', L'+', L',',  L'-', L'.', L'/',
    L'0', L'1', L'2', L'3', L'4', L'5', L'6', L'7', L'8', L'9',  L':', L';', L'<',  L'=', L'>', L'?',
    L'@', L'A', L'B', L'C', L'D', L'E', L'F', L'G', L'H', L'I',  L'J', L'K', L'L',  L'M', L'N', L'O',
    L'P', L'Q', L'R', L'S', L'T', L'U', L'V', L'W', L'X', L'Y',  L'Z', L'[', L'\\', L']', L'^', L'_',
    L'`', L'A', L'B', L'C', L'D', L'E', L'F', L'G', L'H', L'I',  L'J', L'K', L'L',  L'M', L'N', L'O',
    L'P', L'Q', L'R', L'S', L'T', L'U', L'V', L'W', L'X', L'Y',  L'Z', L'{', L'|',  L'}', L'~', 0x7F,
};
