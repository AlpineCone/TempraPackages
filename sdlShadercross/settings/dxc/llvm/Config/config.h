// What the build of DXC finds out about a computer.
#ifndef CONFIG_H
#define CONFIG_H

#include "llvm/Config/llvm-config.h"

#define BUG_REPORT_URL ""
#define ENABLE_TIMESTAMPS 0
#define PACKAGE_NAME "LLVM"
#define PACKAGE_STRING "LLVM 3.7"
#define PACKAGE_VERSION "3.7"
#define RETSIGTYPE void

#define HAVE_CXXABI_H 1
#define HAVE_ERRNO_H 1
#define HAVE_FCNTL_H 1
#define HAVE_FENV_H 1
#define HAVE_INT64_T 1
#define HAVE_INTTYPES_H 1
#define HAVE_LIMITS_H 1
#define HAVE_SIGNAL_H 1
#define HAVE_STDINT_H 1
#define HAVE_STRERROR 1
#define HAVE_STRTOLL 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_UINT64_T 1

#ifdef _WIN32
#define HAVE_DECL_STRERROR_S 1
#define HAVE_LIBPSAPI 1
#define HAVE_LIBSHELL32 1
#define LTDL_SHLIB_EXT ".dll"
#else
#define HAVE_CLOSEDIR 1
#define HAVE_DECL_STRERROR_S 0
#define HAVE_DIRENT_H 1
#define HAVE_FUTIMENS 1
#define HAVE_GETCWD 1
#define HAVE_GETPAGESIZE 1
#define HAVE_GETTIMEOFDAY 1
#define HAVE_ISATTY 1
#define HAVE_MKSTEMP 1
#define HAVE_OPENDIR 1
#define HAVE_PREAD 1
#define HAVE_READDIR 1
#define HAVE_REALPATH 1
#define HAVE_SETENV 1
#define HAVE_STRERROR_R 1
#define HAVE_SYS_MMAN_H 1
#define HAVE_SYS_PARAM_H 1
#define HAVE_SYS_TIME_H 1
#define HAVE_SYS_UIO_H 1
#define HAVE_UNISTD_H 1
#define HAVE_WRITEV 1
#define LTDL_SHLIB_EXT ".so"
#endif

#ifdef __wasm__
#define HAVE_DLFCN_H 1

// A page gets no signals, so LLVM does not have to hold them back while it closes a file.
#include <signal.h>
#define sigprocmask(how, set, old) (0)
#endif

#if !defined(_WIN32) && !defined(__wasm__)
#define HAVE_PTHREAD_GETSPECIFIC 1
#define HAVE_PTHREAD_H 1
#define HAVE_PTHREAD_MUTEX_LOCK 1
#define HAVE_PTHREAD_RWLOCK_INIT 1
#define HAVE_SYS_RESOURCE_H 1
#define HAVE_SYS_WAIT_H 1
#endif

#endif
