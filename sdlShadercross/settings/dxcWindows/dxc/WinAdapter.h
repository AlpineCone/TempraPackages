// The file of this name in DXC imitates Windows on other systems, and is empty on Windows. There,
// 'WinIncludes.h' has everything, but only with the headers of Visual Studio. With those that Tempra
// brings along, it comes from here.
#pragma once

#if defined(__cplusplus) && !defined(_MSC_VER)

#undef _WIN32_WINNT
#undef _WIN32_IE
#define _WIN32_WINNT 0x0601
#define _WIN32_IE 0x0800
#ifndef NOMINMAX
#define NOMINMAX 1
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN 1
#endif
#define NOATOM 1
#define NOCRYPT 1
#define NOGDICAPMASKS 1
#define NOMCX 1
#define NOMETAFILE 1
#define NOSOUND 1

#include <objidl.h>
#include <atlbase.h>
#include <intsafe.h>
#include <strsafe.h>
#include <unknwn.h>
#include <windows.h>

// LLVM and Clang have a function and members with these names.
#undef MemoryFence
#undef interface

// 'PassRegistry.cpp' declares this function again, with another type of the same size.
extern "C" inline unsigned __stdcall dxcCurrentThreadId(void) { return GetCurrentThreadId(); }
#define GetCurrentThreadId dxcCurrentThreadId

// The headers have the names of the interfaces of Windows. DXC gives its own ones to Clang.
template <typename T> constexpr const GUID &__mingw_uuidof() { return _uuidof(T); }

#include "dxc/config.h"

template <class T> void swap(CComHeapPtr<T> &a, CComHeapPtr<T> &b) {
  T *c(a.m_pData);
  a.m_pData = b.m_pData;
  b.m_pData = c;
}

#endif
