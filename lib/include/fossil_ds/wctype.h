#ifndef _C_WCTYPE_H
#define _C_WCTYPE_H

#include <ctype.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* changed: this game's wide functions read tables of their own (ROM 020201AC: literal 020EECF4), not those of ctype.h */
extern const wchar_t __wlower_mapC[__msl_cmap_size];
extern const unsigned short __wctype_mapC[__msl_cmap_size];
extern const wchar_t __wupper_mapC[__msl_cmap_size];

static inline int iswdigit(unsigned int c) {
    return ((c < 0) || (c >= __msl_cmap_size)) ? 0 : (int) (__wctype_mapC[c] & __msl_digit);
}

static inline int iswupper(unsigned int c) {
    return ((c < 0) || (c >= __msl_cmap_size)) ? 0 : (int) (__wctype_mapC[c] & __msl_upper);
}

#ifdef __cplusplus
}
#endif

#endif
