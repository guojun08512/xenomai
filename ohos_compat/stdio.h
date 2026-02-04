#ifndef _OHOS_COMPAT_STDIO_H
#define _OHOS_COMPAT_STDIO_H

#include_next <stdio.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

int __cobalt___vfprintf_chk(FILE *f, int flag, const char *fmt, va_list ap);
int __cobalt___vprintf_chk(int flag, const char *fmt, va_list ap);
int __cobalt___fprintf_chk(FILE *f, int flag, const char *fmt, ...);
int __cobalt___printf_chk(int flag, const char *fmt, ...);

#ifdef __cplusplus
}
#endif

#endif