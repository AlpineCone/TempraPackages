// DirectX writes the name of this file in another way than the headers of Windows here do.
#pragma once

#include_next <oaidl.h>

// The headers of DirectX need these, and 'WinAdapter.h' takes the second one away.
#undef DECLSPEC_UUID
#define DECLSPEC_UUID(name) __declspec(uuid(name))
#ifndef interface
#define interface struct
#endif
