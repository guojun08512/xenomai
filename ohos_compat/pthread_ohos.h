#ifndef _OHOS_COMPAT_PTHREAD_H
#define _OHOS_COMPAT_PTHREAD_H

#include_next <pthread.h>

/* 1. 映射 Glibc 特有的宏到 POSIX 标准宏 */
#ifndef PTHREAD_MUTEX_ROBUST_NP
  #ifdef PTHREAD_MUTEX_ROBUST
    #define PTHREAD_MUTEX_ROBUST_NP PTHREAD_MUTEX_ROBUST
  #else
    #define PTHREAD_MUTEX_ROBUST_NP 1
  #endif
#endif

#ifndef PTHREAD_MUTEX_STALLED_NP
  #ifdef PTHREAD_MUTEX_STALLED
    #define PTHREAD_MUTEX_STALLED_NP PTHREAD_MUTEX_STALLED
  #else
    #define PTHREAD_MUTEX_STALLED_NP 0
  #endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* 2. 强制声明缺失的取消相关函数 */
int pthread_setcancelstate(int state, int *oldstate);
int pthread_setcanceltype(int type, int *oldtype);
int pthread_cancel(pthread_t thread);
void pthread_testcancel(void);

#ifdef __cplusplus
}
#endif

#endif