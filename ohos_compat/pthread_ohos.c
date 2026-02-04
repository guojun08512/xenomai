#define _GNU_SOURCE
#include <pthread.h> 
#include <signal.h>
#include <unistd.h>
#include <errno.h>
#include <stdatomic.h>

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

void error_at_line(int status, int errnum, const char *filename,
                   unsigned int linenum, const char *format, ...) 
{
    va_list ap;

    fprintf(stderr, "%s:%u: ", filename, linenum);
    
    va_start(ap, format);
    vfprintf(stderr, format, ap);
    va_end(ap);

    if (errnum) {
        fprintf(stderr, ": %s", strerror(errnum));
    }
    fprintf(stderr, "\n");

    if (status) {
        exit(status);
    }
}

#ifndef SIGCANCEL
#define SIGCANCEL (SIGRTMIN + 2)
#endif

/* 模拟 glibc 的取消行为 */
static void cancellation_handler(int sig) {
    /* * PTHREAD_CANCELED 通常定义为 (void *)-1
     * 这里的调用会终止线程，并触发 thread_local 析构函数
     */
    pthread_exit(PTHREAD_CANCELED);
}

/* 导出符号：覆盖 libc 中缺失或弱定义的符号 */
int pthread_cancel(pthread_t thread) {
    /* 通过信号触发目标线程异步退出 */
    return pthread_kill(thread, SIGCANCEL);
}

int pthread_setcancelstate(int state, int *oldstate) {
    /* * 完整实现需要 thread_local 变量记录。
     * 临时方案：默认返回成功，让 Xenomai 的初始化逻辑通过。
     */
    if (oldstate) *oldstate = PTHREAD_CANCEL_ENABLE;
    return 0;
}

int pthread_setcanceltype(int type, int *oldtype) {
    if (oldtype) *oldtype = PTHREAD_CANCEL_DEFERRED;
    return 0;
}

void pthread_testcancel(void) {
    /* 协作式取消点：在 OHOS 上可以留空，或根据标志位自行检查 */
}

/* 自动初始化：在 .so 加载时自动运行 */
__attribute__((constructor))
static void init_cancellation_signal() {
    struct sigaction sa;
    sa.sa_handler = cancellation_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART; /* 避免干扰其他系统调用 */
    sigaction(SIGCANCEL, &sa, NULL);
}