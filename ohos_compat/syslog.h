#ifndef _OHOS_COMPAT_SYSLOG_H
#define _OHOS_COMPAT_SYSLOG_H

#include_next <syslog.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

void __cobalt___vsyslog_chk(int pri, int flag, const char *fmt, va_list ap);
void __cobalt___syslog_chk(int pri, int flag, const char *fmt, ...);

#ifdef __cplusplus
}
#endif

#endif