// What the build of DXC finds out about a computer, for the headers of LLVM.
#ifndef LLVM_CONFIG_H
#define LLVM_CONFIG_H

#define LLVM_DEFAULT_TARGET_TRIPLE "dxil-ms-dx"
#define LLVM_HAS_ATOMICS 1
#define LLVM_HOST_TRIPLE ""
#define LLVM_PREFIX "."
#define LLVM_VERSION_MAJOR 3
#define LLVM_VERSION_MINOR 7
#define LLVM_VERSION_PATCH 0
#define LLVM_VERSION_STRING "3.7"

#ifdef __wasm__
#define LLVM_ENABLE_THREADS 0
#else
#define LLVM_ENABLE_THREADS 1
#endif

#ifdef _WIN32
#define LLVM_ON_WIN32 1
#else
#define LLVM_ON_UNIX 1
#endif

#endif
