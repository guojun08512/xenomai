#ifndef _OHOS_COMPAT_FCNTL_H
#define _OHOS_COMPAT_FCNTL_H

#include_next <fcntl.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 修正 musl 缺失的 open64 声明，以满足 -Wmissing-prototypes */
int __cobalt_open64(const char *path, int oflag, ...);

#ifndef __OPEN_NEEDS_MODE
#define __OPEN_NEEDS_MODE(oflag) (((oflag) & O_CREAT) || ((oflag) & O_TMPFILE))
#endif

#ifdef __cplusplus
}
#endif

#endif