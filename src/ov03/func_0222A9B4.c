#include "types.h"

/* Thumb. Stores a value in the first word of an output record and fills the rest from a parsed
   input record via func_ov03_0222A9F8 (tail call). */
extern s32 func_ov03_0222A9F8(void *in, void *out);

s32 func_ov03_0222A9B4(s32 *out, void *in, s32 v)
{
    *out = v;
    return func_ov03_0222A9F8(in, out + 1);
}
