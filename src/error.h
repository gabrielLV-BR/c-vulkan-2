#if !defined(__error_h__)
#define __error_h__

#include <stdio.h>
#include <stdarg.h>

void error(const char *fmt, ...);
void info(const char *fmt, ...);
#endif // __error_h__
