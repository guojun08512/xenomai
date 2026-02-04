#ifndef _OHOS_COMPAT_SYS_MMAN_H
#define _OHOS_COMPAT_SYS_MMAN_H

#include_next <sys/mman.h>

#ifdef __cplusplus
extern "C" {
#endif

void *__cobalt_mmap64(void *addr, size_t length, int prot, int flags, int fd, off_t offset);

#ifdef __cplusplus
}
#endif

#endif