#ifndef _STDARG_H
#define _STDARG_H
typedef char *va_list;
#define __fourbytealign(n) ((((unsigned long)(n)) + 3U) & ~3U)
/* the parameter's address is rounded down to 4, as in CodeWarrior's library (ROM: bic r1, r1, #3 in 02010750, 020108F8) */
#define va_start(ap, parm) ((ap) = (va_list)(((unsigned long)&(parm) & ~3) + __fourbytealign(sizeof(parm))))
#define va_arg(ap, type) (*(type *)((ap += __fourbytealign(sizeof(type))) - __fourbytealign(sizeof(type))))
#define va_end(ap) ((void)0)
#define va_copy(d, s) ((d) = (s))
#endif
