// The two interfaces of Microsoft's DIA SDK that DXC names when it is asked for what PIX shows about
// a shader. SDL_shadercross never asks, and no object with these interfaces is ever made here.
#pragma once

#include <objidl.h>
#include <unknwn.h>

struct __declspec(uuid("2F609EE1-D1C8-4E24-8288-3326BADCD211")) IDiaSession : public IUnknown {};

struct __declspec(uuid("79F1BB5F-B66E-48E5-B6A9-1545C323CA3D")) IDiaDataSource : public IUnknown {
  virtual HRESULT STDMETHODCALLTYPE loadDataFromIStream(IStream *stream) = 0;
  virtual HRESULT STDMETHODCALLTYPE openSession(IDiaSession **session) = 0;
};
