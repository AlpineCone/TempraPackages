// DXC has parts for editors and for debugging tools, which SDL_shadercross never asks for. They are
// not in this package. Whoever asks for them hears that they are not there.
#include "dxc/Support/WinIncludes.h"
#undef interface // Clang has members with this name, and Windows a macro.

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

#if defined(_WIN32) && !defined(_MSC_VER)
// What Clang knows about its language are constants here. They have a value where they are declared, but
// some places take their address. DXC leaves this part out on Windows, for Microsoft's linker.
#define LANGOPT(Name, Bits, Default, Description) const unsigned clang::LangOptionsBase::Name;
#define LANGOPT_BOOL(Name, Default, Description) const bool clang::LangOptionsBase::Name;
#define ENUM_LANGOPT(Name, Type, Bits, Default, Description)
#include "clang/Basic/LangOptions.fixed.def"
#endif

#ifdef __wasm__
#include <dlfcn.h>

// DXC looks for other libraries and for the path of the program this way. A page has neither.
extern "C" int dladdr(const void *, Dl_info *) { return 0; }
extern "C" int dlclose(void *) { return 0; }
extern "C" char *dlerror() { return nullptr; }
extern "C" void *dlopen(const char *, int) { return nullptr; }
extern "C" void *dlsym(void *, const char *) { return nullptr; }
#endif

#ifdef _WIN32
HRESULT CreateDxcDiaDataSource(REFIID, LPVOID *result) {
  *result = nullptr;
  return E_NOTIMPL;
}

// As a DLL, DXC gets ready when Windows loads it, after all of its constructors. In a program, it gets
// ready when SDL_shadercross asks for something the first time. The project file gives both functions
// their names: this one stands in for 'DxcCreateInstance' there, and 'dxcMain' is the 'DllMain' of DXC,
// so that it is not the one of a DLL that uses this package.
BOOL WINAPI dxcMain(HINSTANCE, DWORD reason, LPVOID);

namespace {
struct Library {
  Library() { dxcMain(nullptr, DLL_PROCESS_ATTACH, nullptr); }
  ~Library() { dxcMain(nullptr, DLL_PROCESS_DETACH, nullptr); }
};
} // namespace

extern "C" HRESULT __stdcall dxcCreateInstance(REFCLSID wanted, REFIID kind, LPVOID *result) {
  static const Library library;
  return DxcCreateInstance(wanted, kind, result);
}
#endif
