// The few parts of ATL that DXC uses. ATL itself comes with Visual Studio and may not be shared, so these
// are the ones that DXC has for other systems, from its 'include/dxc/WinAdapter.h', and they are under
// the same license. What that file does with functions of Linux is done with those of Windows here.
#pragma once

#include <objbase.h>
#include <oleauto.h>
#include <windows.h>

#include <cassert>
#include <cstring>
#include <vector>

#define _ATL_DECLSPEC_ALLOCATOR
#define ATLASSERT assert

class CComAllocator {
public:
  static void *Allocate(size_t size) throw() { return CoTaskMemAlloc(size); }
  static void *Reallocate(void *old, size_t size) throw() { return CoTaskMemRealloc(old, size); }
  static void Free(void *old) throw() { CoTaskMemFree(old); }
};

template <class T> class CComPtrBase {
protected:
  CComPtrBase() throw() { p = nullptr; }
  CComPtrBase(T *lp) throw() {
    p = lp;
    if (p != nullptr)
      p->AddRef();
  }
  void Swap(CComPtrBase &other) {
    T *pTemp = p;
    p = other.p;
    other.p = pTemp;
  }

public:
  ~CComPtrBase() throw() {
    if (p) {
      p->Release();
      p = nullptr;
    }
  }
  operator T *() const throw() { return p; }
  T &operator*() const { return *p; }
  T *operator->() const { return p; }
  T **operator&() throw() {
    assert(p == nullptr);
    return &p;
  }
  bool operator!() const throw() { return (p == nullptr); }
  bool operator<(T *pT) const throw() { return p < pT; }
  bool operator!=(T *pT) const { return !operator==(pT); }
  bool operator==(T *pT) const throw() { return p == pT; }

  // Release the interface and set to nullptr
  void Release() throw() {
    T *pTemp = p;
    if (pTemp) {
      p = nullptr;
      pTemp->Release();
    }
  }

  // Attach to an existing interface (does not AddRef)
  void Attach(T *p2) throw() {
    if (p) {
      ULONG ref = p->Release();
      (void)(ref);
      // Attaching to the same object only works if duplicate references are
      // being coalesced.  Otherwise re-attaching will cause the pointer to be
      // released and may cause a crash on a subsequent dereference.
      assert(ref != 0 || p2 != p);
    }
    p = p2;
  }

  // Detach the interface (does not Release)
  T *Detach() throw() {
    T *pt = p;
    p = nullptr;
    return pt;
  }

  HRESULT CopyTo(T **ppT) throw() {
    assert(ppT != nullptr);
    if (ppT == nullptr)
      return E_POINTER;
    *ppT = p;
    if (p)
      p->AddRef();
    return S_OK;
  }

  template <class Q> HRESULT QueryInterface(Q **pp) const throw() {
    assert(pp != nullptr);
    return p->QueryInterface(__uuidof(Q), (void **)pp);
  }

  T *p;
};

template <class T> class CComPtr : public CComPtrBase<T> {
public:
  CComPtr() throw() {}
  CComPtr(T *lp) throw() : CComPtrBase<T>(lp) {}
  CComPtr(const CComPtr<T> &lp) throw() : CComPtrBase<T>(lp.p) {}
  T *operator=(T *lp) throw() {
    if (*this != lp) {
      CComPtr(lp).Swap(*this);
    }
    return *this;
  }

  inline bool IsEqualObject(IUnknown *pOther) throw() {
    if (this->p == nullptr && pOther == nullptr)
      return true; // They are both NULL objects

    if (this->p == nullptr || pOther == nullptr)
      return false; // One is NULL the other is not

    CComPtr<IUnknown> punk1;
    CComPtr<IUnknown> punk2;
    this->p->QueryInterface(__uuidof(IUnknown), (void **)&punk1);
    pOther->QueryInterface(__uuidof(IUnknown), (void **)&punk2);
    return punk1 == punk2;
  }

  void ComPtrAssign(IUnknown **pp, IUnknown *lp, REFIID riid) {
    IUnknown *pTemp = *pp; // takes ownership
    if (lp == nullptr || FAILED(lp->QueryInterface(riid, (void **)pp)))
      *pp = nullptr;
    if (pTemp)
      pTemp->Release();
  }

  template <typename Q> T *operator=(const CComPtr<Q> &lp) throw() {
    if (!this->IsEqualObject(lp)) {
      ComPtrAssign((IUnknown **)&this->p, lp, __uuidof(T));
    }
    return *this;
  }

  // NOTE: This conversion constructor is not part of the official CComPtr spec;
  // however, it is needed to convert CComPtr<Q> to CComPtr<T> where T derives
  // from Q on Clang. MSVC compiles this conversion as first a call to
  // CComPtr<Q>::operator T*, followed by CComPtr<T>(T*), but Clang fails to
  // compile with error: no viable conversion from 'CComPtr<Q>' to 'CComPtr<T>'.
  template <typename Q>
  CComPtr(const CComPtr<Q> &lp) throw() : CComPtrBase<T>(lp.p) {}

  T *operator=(const CComPtr<T> &lp) throw() {
    if (*this != lp) {
      CComPtr(lp).Swap(*this);
    }
    return *this;
  }

  CComPtr(CComPtr<T> &&lp) throw() : CComPtrBase<T>() { lp.Swap(*this); }

  T *operator=(CComPtr<T> &&lp) throw() {
    if (*this != lp) {
      CComPtr(static_cast<CComPtr &&>(lp)).Swap(*this);
    }
    return *this;
  }
};

template <class T, class Allocator = CComAllocator> class CHeapPtrBase {
protected:
  CHeapPtrBase() throw() : m_pData(NULL) {}
  CHeapPtrBase(CHeapPtrBase<T, Allocator> &p) throw() {
    m_pData = p.Detach(); // Transfer ownership
  }
  explicit CHeapPtrBase(T *pData) throw() : m_pData(pData) {}

public:
  ~CHeapPtrBase() throw() { Free(); }

protected:
  CHeapPtrBase<T, Allocator> &operator=(CHeapPtrBase<T, Allocator> &p) throw() {
    if (m_pData != p.m_pData)
      Attach(p.Detach()); // Transfer ownership
    return *this;
  }

public:
  operator T *() const throw() { return m_pData; }
  T *operator->() const throw() {
    assert(m_pData != NULL);
    return m_pData;
  }

  T **operator&() throw() {
    assert(m_pData == NULL);
    return &m_pData;
  }

  // Allocate a buffer with the given number of bytes
  bool AllocateBytes(size_t nBytes) throw() {
    assert(m_pData == NULL);
    m_pData = static_cast<T *>(Allocator::Allocate(nBytes * sizeof(char)));
    if (m_pData == NULL)
      return false;

    return true;
  }

  // Attach to an existing pointer (takes ownership)
  void Attach(T *pData) throw() {
    Allocator::Free(m_pData);
    m_pData = pData;
  }

  // Detach the pointer (releases ownership)
  T *Detach() throw() {
    T *pTemp = m_pData;
    m_pData = NULL;
    return pTemp;
  }

  // Free the memory pointed to, and set the pointer to NULL
  void Free() throw() {
    Allocator::Free(m_pData);
    m_pData = NULL;
  }

  // Reallocate the buffer to hold a given number of bytes
  bool ReallocateBytes(size_t nBytes) throw() {
    T *pNew;
    pNew =
        static_cast<T *>(Allocator::Reallocate(m_pData, nBytes * sizeof(char)));
    if (pNew == NULL)
      return false;
    m_pData = pNew;

    return true;
  }

public:
  T *m_pData;
};

template <typename T, class Allocator = CComAllocator>
class CHeapPtr : public CHeapPtrBase<T, Allocator> {
public:
  CHeapPtr() throw() {}
  CHeapPtr(CHeapPtr<T, Allocator> &p) throw() : CHeapPtrBase<T, Allocator>(p) {}
  explicit CHeapPtr(T *p) throw() : CHeapPtrBase<T, Allocator>(p) {}
  CHeapPtr<T> &operator=(CHeapPtr<T, Allocator> &p) throw() {
    CHeapPtrBase<T, Allocator>::operator=(p);
    return *this;
  }

  // Allocate a buffer with the given number of elements
  bool Allocate(size_t nElements = 1) throw() {
    size_t nBytes = nElements * sizeof(T);
    return this->AllocateBytes(nBytes);
  }

  // Reallocate the buffer to hold a given number of elements
  bool Reallocate(size_t nElements) throw() {
    size_t nBytes = nElements * sizeof(T);
    return this->ReallocateBytes(nBytes);
  }
};

template <typename T> using CComHeapPtr = CHeapPtr<T, CComAllocator>;

// The length in the brackets is a part of ATL's interface, and not used here.
template <int Length = 128> class CW2AEX {
public:
  CW2AEX(LPCWSTR text, UINT codePage = CP_UTF8) : m_psz(nullptr) {
    if (text != nullptr) {
      const int size = WideCharToMultiByte(codePage, 0, text, -1, nullptr, 0, nullptr, nullptr);
      m_psz = new char[size + 1]();
      WideCharToMultiByte(codePage, 0, text, -1, m_psz, size, nullptr, nullptr);
    }
  }
  CW2AEX(const CW2AEX &) = delete;
  CW2AEX &operator=(const CW2AEX &) = delete;
  ~CW2AEX() { delete[] m_psz; }
  operator LPSTR() const { return m_psz; }

  char *m_psz;
};
typedef CW2AEX<> CW2A;

template <int Length = 128> class CA2WEX {
public:
  CA2WEX(LPCSTR text, UINT codePage = CP_UTF8) : m_psz(nullptr) {
    if (text != nullptr) {
      const int size = MultiByteToWideChar(codePage, 0, text, -1, nullptr, 0);
      m_psz = new wchar_t[size + 1]();
      MultiByteToWideChar(codePage, 0, text, -1, m_psz, size);
    }
  }
  CA2WEX(const CA2WEX &) = delete;
  CA2WEX &operator=(const CA2WEX &) = delete;
  ~CA2WEX() { delete[] m_psz; }
  operator LPWSTR() const { return m_psz; }

  wchar_t *m_psz;
};
typedef CA2WEX<> CA2W;

class CHandle {
public:
  CHandle() : m_h(nullptr) {}
  explicit CHandle(HANDLE handle) : m_h(handle) {}
  CHandle(const CHandle &) = delete;
  CHandle &operator=(const CHandle &) = delete;
  ~CHandle() { Close(); }
  operator HANDLE() const throw() { return m_h; }
  void Attach(HANDLE handle) throw() { m_h = handle; }
  void Close() throw() {
    if (m_h != nullptr) {
      CloseHandle(m_h);
      m_h = nullptr;
    }
  }

  HANDLE m_h;
};

class CComBSTR {
public:
  CComBSTR() : m_str(nullptr) {}
  CComBSTR(LPCWSTR text) : m_str(SysAllocString(text)) {}
  CComBSTR(int size, LPCWSTR text) : m_str(SysAllocStringLen(text, size)) {}
  CComBSTR(const CComBSTR &other) : m_str(other.Copy()) {}
  CComBSTR &operator=(const CComBSTR &other) {
    if (this != &other) {
      Attach(other.Copy());
    }
    return *this;
  }
  ~CComBSTR() throw() { SysFreeString(m_str); }
  unsigned int Length() const throw() { return SysStringLen(m_str); }
  operator BSTR() const throw() { return m_str; }
  bool operator==(const CComBSTR &other) const throw() {
    return Length() == other.Length() && (Length() == 0 || memcmp(m_str, other.m_str, Length() * sizeof(wchar_t)) == 0);
  }
  BSTR *operator&() throw() { return &m_str; }
  BSTR Copy() const throw() { return m_str == nullptr ? nullptr : SysAllocStringLen(m_str, Length()); }
  void Attach(BSTR text) throw() {
    SysFreeString(m_str);
    m_str = text;
  }
  BSTR Detach() throw() {
    BSTR text = m_str;
    m_str = nullptr;
    return text;
  }
  void Empty() throw() { Attach(nullptr); }

  BSTR m_str;
};
