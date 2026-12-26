// DirectX writes the name of this file in another way than the headers of Windows here do.
#pragma once

#include_next <oaidl.h>

// 'WinAdapter.h' takes this away, and the headers of DirectX need it.
#ifndef interface
#define interface struct
#endif
