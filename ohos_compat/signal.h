#ifndef _OHOS_COMPAT_SIGNAL_H
#define _OHOS_COMPAT_SIGNAL_H

#include_next <signal.h>

/* 1. 修复 siginfo_t 成员名 */
#ifndef _sifields
#define _sifields __si_fields
#endif

/* 2. 补齐缺失的常量 */
#ifndef SIGEV_THREAD_ID
#define SIGEV_THREAD_ID 4
#endif

/* 3. 终极兼容：直接在宏里解决路径问题 */

// 首先，清除之前所有的尝试
#undef _sigev_un
#undef sigev_notify_thread_id


#define _sigev_un sigev_value

#define sigev_notify_thread_id  _sigev_un.sival_int; *((int*)((char*)&sev.sigev_notify + 4))

#ifndef sigevent_t
typedef struct sigevent sigevent_t;
#endif

#endif