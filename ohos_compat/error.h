#ifndef _OHOS_COMPAT_ERROR_H
#define _OHOS_COMPAT_ERROR_H

#include <err.h>
#include <errno.h>
#include <stdlib.h>
void error_at_line(int status, int errnum, const char *filename,
                   unsigned int linenum, const char *format, ...);
// 模拟 GNU error() 函数
static inline void error(int status, int errnum, const char *format, ...) {
    va_list ap;
    va_start(ap, format);
    if (status) {
        verr(status, format, ap);
    } else {
        vwarn(format, ap);
    }
    va_end(ap);
}

#endif