#!/bin/bash
set -e -u -o pipefail

PROJECT_DIR="$(pwd)"
COMPAT_DIR="$PROJECT_DIR/ohos_compat"
OHOS_SDK="$HOME/Library/OpenHarmony/Sdk/18/native"
OHOS_LLVM="$OHOS_SDK/llvm"
OHOS_CC="$OHOS_LLVM/bin/clang"
OHOS_AR="$OHOS_LLVM/bin/llvm-ar"
OHOS_SYSROOT="$OHOS_SDK/sysroot"

target_triple="aarch64-linux-ohos"

COBALT_LIB_DIR="$PROJECT_DIR/lib/cobalt/.libs"
COPPER_LIB_DIR="$PROJECT_DIR/lib/copperplate/.libs"

# 1. 明确定义三个关键的头文件路径
# 注意：target_triple 的路径往往包含 bits/pthreadtypes.h，非常重要
SYS_INC_BASE="$OHOS_SYSROOT/usr/include"
SYS_INC_TARGET="$OHOS_SYSROOT/usr/include/$target_triple"

# 2. 执行编译
# 删掉代码里的 #define _GNU_SOURCE 以消除第一个 warning
# 使用 -v 参数，如果报错，它会打印出编译器到底找了哪些目录
$OHOS_CC --target=$target_triple \
    --sysroot=$OHOS_SYSROOT \
    -isystem "$SYS_INC_BASE" \
    -isystem "$SYS_INC_TARGET" \
    -O2 -fPIC \
    -c "$COMPAT_DIR/pthread_ohos.c" -o "$COMPAT_DIR/pthread_ohos.o" -v

# 3. 生成库
$OHOS_AR rc "$COMPAT_DIR/libohos_pthread.a" "$COMPAT_DIR/pthread_ohos.o"

# 3. 配置编译参数
MY_CFLAGS="-g -O2 -D_GNU_SOURCE \
-D__XENO_SIMD_GENERIC__ \
-D_sifields=__si_fields \
-DPTHREAD_MUTEX_ROBUST_NP=PTHREAD_MUTEX_ROBUST \
-DPTHREAD_MUTEX_RECURSIVE_NP=PTHREAD_MUTEX_RECURSIVE \
-Wno-error \
--sysroot=$OHOS_SYSROOT"

MY_LDFLAGS="--target=$target_triple --sysroot=$OHOS_SYSROOT \
-L$OHOS_SYSROOT/usr/lib/$target_triple \
-L$COBALT_LIB_DIR \
-L$COPPER_LIB_DIR \
-L$COMPAT_DIR \
--rtlib=compiler-rt \
-fuse-ld=lld \
-lohos_pthread"

echo "--- Starting Configure ---"
./configure \
    --host="aarch64-linux" \
    --with-core=cobalt \
    --prefix="$PROJECT_DIR/ohos" \
    --enable-smp \
    --enable-static \
    --disable-shared \
    --disable-debug \
    --disable-assert \
    --disable-demo \
    --disable-testsuite \
    CC="$OHOS_CC --target=$target_triple" \
    AR="$OHOS_AR" \
    RANLIB="$OHOS_LLVM/bin/llvm-ranlib" \
    CFLAGS="$MY_CFLAGS" \
    LDFLAGS="$MY_LDFLAGS" \
    --with-testdir="$COMPAT_DIR"

echo "--- Starting Build ---"
export OHOS_LDFLAGS="--target=aarch64-linux-ohos --sysroot=$OHOS_SYSROOT"
make -j$(sysctl -n hw.ncpu) AM_CFLAGS="$MY_CFLAGS -isystem $COMPAT_DIR"