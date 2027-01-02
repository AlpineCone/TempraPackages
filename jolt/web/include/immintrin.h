// Written for this package. Jolt wants the instructions of SSE4.2, and the other files here have them for WebAssembly.
// They look for macros that say so. Other libraries would understand these as a processor of Intel, so they end here.
#ifndef TEMPRA_JOLT_IMMINTRIN_H
#define TEMPRA_JOLT_IMMINTRIN_H

#define __SSE__ 1
#define __SSE2__ 1
#define __SSE3__ 1
#define __SSSE3__ 1
#define __SSE4_1__ 1
#define __SSE4_2__ 1

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#pragma clang diagnostic ignored "-W#pragma-messages"
#pragma clang diagnostic ignored "-Wimplicit-const-int-float-conversion"
#include <nmmintrin.h>
#pragma clang diagnostic pop

#undef __SSE__
#undef __SSE2__
#undef __SSE3__
#undef __SSSE3__
#undef __SSE4_1__
#undef __SSE4_2__

#endif
