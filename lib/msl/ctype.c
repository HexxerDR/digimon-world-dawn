/* The character tables behind <ctype.h> (ctype.c of CodeWarrior's C library), data only: for each character below 128 its
 * small letter, its capital letter and its classes.
 * Public code: pokebw2, lib/msl/src/ctype.c (the same three objects in the same order); the names of the tables and of the class
 * bits are those of the fossil-fighters header, which the other files of the C library use here. */
#include <ctype.h>

const unsigned char __upper_mapC[__msl_cmap_size] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
    ' ',  '!',  '"',  '#',  '$',  '%',  '&',  '\'', '(',  ')',  '*',  '+',  ',',  '-',  '.',  '/',
    '0',  '1',  '2',  '3',  '4',  '5',  '6',  '7',  '8',  '9',  ':',  ';',  '<',  '=',  '>',  '?',
    '@',  'A',  'B',  'C',  'D',  'E',  'F',  'G',  'H',  'I',  'J',  'K',  'L',  'M',  'N',  'O',
    'P',  'Q',  'R',  'S',  'T',  'U',  'V',  'W',  'X',  'Y',  'Z',  '[',  '\\', ']',  '^',  '_',
    '`',  'A',  'B',  'C',  'D',  'E',  'F',  'G',  'H',  'I',  'J',  'K',  'L',  'M',  'N',  'O',
    'P',  'Q',  'R',  'S',  'T',  'U',  'V',  'W',  'X',  'Y',  'Z',  '{',  '|',  '}',  '~',  0x7F,
};

const unsigned char __lower_mapC[__msl_cmap_size] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
    ' ',  '!',  '"',  '#',  '$',  '%',  '&',  '\'', '(',  ')',  '*',  '+',  ',',  '-',  '.',  '/',
    '0',  '1',  '2',  '3',  '4',  '5',  '6',  '7',  '8',  '9',  ':',  ';',  '<',  '=',  '>',  '?',
    '@',  'a',  'b',  'c',  'd',  'e',  'f',  'g',  'h',  'i',  'j',  'k',  'l',  'm',  'n',  'o',
    'p',  'q',  'r',  's',  't',  'u',  'v',  'w',  'x',  'y',  'z',  '[',  '\\', ']',  '^',  '_',
    '`',  'a',  'b',  'c',  'd',  'e',  'f',  'g',  'h',  'i',  'j',  'k',  'l',  'm',  'n',  'o',
    'p',  'q',  'r',  's',  't',  'u',  'v',  'w',  'x',  'y',  'z',  '{',  '|',  '}',  '~',  0x7F,
};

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

const unsigned short __ctype_mapC[__msl_cmap_size] = {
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
