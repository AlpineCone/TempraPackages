// DXC has parts for editors and for debugging tools, which SDL_shadercross never asks for. They are
// not in this package. Whoever asks for them hears that they are not there.
#include "dxc/Support/WinIncludes.h"

#include "clang/Lex/Preprocessor.h"
#include "dxc/Support/DxcLangExtensionsHelper.h"
#include "dxc/dxcapi.h"

HRESULT CreateDxcIntelliSense(REFIID, LPVOID *result) throw() {
  *result = nullptr;
  return E_NOTIMPL;
}

HRESULT CreateDxcRewriter(REFIID, LPVOID *result) {
  *result = nullptr;
  return E_NOTIMPL;
}

// Names that a program told DXC to look out for, which it can do only through an interface that
// SDL_shadercross does not use.
hlsl::ParsedSemanticDefineList hlsl::CollectSemanticDefinesParsedByCompiler(
    clang::CompilerInstance &, DxcLangExtensionsHelper *) {
  return {};
}

#ifdef __wasm__
#include <dlfcn.h>

// DXC asks for the path of the program this way, and a page has none.
extern "C" int dladdr(const void *, Dl_info *) { return 0; }
#endif

#ifdef _WIN32
HRESULT CreateDxcDiaDataSource(REFIID, LPVOID *result) {
  *result = nullptr;
  return E_NOTIMPL;
}

// As a DLL, DXC gets ready when Windows loads it. In a program it has to happen before 'main'. The
// project file calls its function 'dxcMain', so that it is not the one of a DLL that uses this package.
BOOL WINAPI dxcMain(HINSTANCE, DWORD reason, LPVOID);

namespace {
struct Start {
  Start() { dxcMain(nullptr, DLL_PROCESS_ATTACH, nullptr); }
  ~Start() { dxcMain(nullptr, DLL_PROCESS_DETACH, nullptr); }
} start;
} // namespace
#endif
