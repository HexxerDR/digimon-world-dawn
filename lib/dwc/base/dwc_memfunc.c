/* dwc_memfunc of the DWC library (NitroDWC): the game's own memory functions, handed on to the library.
 * Public code: ntrtwl, NitroDWC/libraries/base/src/dwc_memfunc.c (a newer version of the library). DWCi_GsMemalign is not in the
 * ROM, nothing calls it. Changed by hand, older version, after the ROM and our own matched C (src/arm9/func_<address>.c):
 *    no header with signature and size in front of each block; the three static functions for it are not in the ROM:
 *      DWC_AllocEx 0209BAD8 and DWC_Free 0209BAB8 only hand on their arguments, DWC_Alloc 0209BAF8 calls s_alloc itself,
 *      DWC_ReallocEx 0209BA28 copies the new size and frees with the old size of its caller (ROM 0209BA6C, 0209BA84) */
#include <nitro.h>
#include <base/dwc_memfunc.h>

static DWCAllocEx s_alloc;
static DWCFreeEx s_free;

void DWC_SetMemFunc (DWCAllocEx alloc, DWCFreeEx free)
{
    s_alloc = alloc;
    s_free = free;
}

void * DWC_Alloc (DWCAllocType name, u32 size)
{
    return s_alloc(name, size, 32);
}

void * DWC_AllocEx (DWCAllocType name, u32 size, int align)
{
    SDK_ASSERTMSG(s_alloc, "DWC_MEMFUNC: Allocator function isn't defined.\n");
    SDK_ASSERTMSG((align <= 32) && (align >= -32), "DWC_Alloc() dosen't support to align over 32 bytes order");

    return s_alloc(name, size, align);
}

void DWC_Free (DWCAllocType name, void * ptr, u32 size)
{
    SDK_ASSERTMSG(s_free, "DWC_MEMFUNC: Free function isn't defined.\n");

    s_free(name, ptr, size);
}

void * DWC_Realloc (DWCAllocType name, void * ptr, u32 oldsize, u32 newsize)
{
    return DWC_ReallocEx(name, ptr, oldsize, newsize, 32);
}

void * DWC_ReallocEx (DWCAllocType name, void * ptr, u32 oldsize, u32 newsize, int align)
{
    void * newptr;

    newptr = s_alloc(name, newsize, align);

    if (newptr == NULL) {
        return NULL;
    }

    if (ptr != NULL) {
        MI_CpuCopy8(ptr, newptr, newsize);
        s_free(name, ptr, oldsize);
    }

    return newptr;
}

void * DWCi_GsMalloc (size_t size)
{
    return DWC_Alloc(DWC_ALLOCTYPE_GS, (u32)size);
}

void * DWCi_GsRealloc (void * ptr, size_t size)
{
    return DWC_Realloc(DWC_ALLOCTYPE_GS, ptr, (u32)size, (u32)size);
}

void DWCi_GsFree (void * ptr)
{
    DWC_Free(DWC_ALLOCTYPE_GS, ptr, 0);
}

void * DWCi_GsMemalign (size_t boundary, size_t size)
{
    return DWC_AllocEx(DWC_ALLOCTYPE_GS, (u32)size, (int)boundary);
}