/* ov03_0224b6b8: points and rectangles of the Wi-Fi setup screen (foundation.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

const Ov03Rect data_0225027C = { 0, 0, 256, 192 };

/* 0x0224B704 DWCi_InputCoord */
void func_ov03_0224B704(u16 x, u16 y, Ov03Point *point)
{
    point->x = x;
    point->y = y;
}

/* 0x0224B6EC DWCi_InputRect */
void func_ov03_0224B6EC(s32 left, s32 top, s32 right, s32 bottom, Ov03Rect *rect)
{
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

/* 0x0224B6B8 DWCi_Coord2Rect */
void func_ov03_0224B6B8(const Ov03Point *position, const Ov03Point *size, Ov03Rect *rect)
{
    rect->left = position->x;
    rect->top = position->y;
    rect->right = position->x + size->x;
    rect->bottom = position->y + size->y;
}
