#include "types.h"
#include "arm9_j.h"
typedef struct { s16 max; s16 h2; s16 h4; s16 h6; s16 cur; } G;
extern G g_02170F38;
s32 func_arm9_02066FBC(s16 a) { s16 old = g_02170F38.cur; g_02170F38.cur = old + a; if (g_02170F38.cur > g_02170F38.max) { g_02170F38.cur = g_02170F38.cur - a; return -1; } return old; }
