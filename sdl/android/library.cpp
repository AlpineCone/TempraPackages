// The file of SDL for devices with USB is C++, and needs only these functions from the library of
// C++. If a program brings the whole library, that one's are taken.
#include <stdlib.h>

#define WEAK __attribute__((weak))

WEAK void* operator new(size_t size) { return malloc(size == 0 ? 1 : size); }
WEAK void* operator new[](size_t size) { return malloc(size == 0 ? 1 : size); }
WEAK void operator delete(void* place) noexcept { free(place); }
WEAK void operator delete[](void* place) noexcept { free(place); }
WEAK void operator delete(void* place, size_t) noexcept { free(place); }
WEAK void operator delete[](void* place, size_t) noexcept { free(place); }

// Nothing in that file throws an exception, so none of these is ever called.
namespace std
{
[[noreturn]] WEAK void terminate() noexcept { abort(); }
}

extern "C"
{
WEAK void __gxx_personality_v0() { abort(); }
WEAK void _Unwind_Resume() { abort(); }
WEAK void* __cxa_begin_catch(void*) { abort(); }
}
