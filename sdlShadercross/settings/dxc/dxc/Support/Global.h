// DXC uses 'std::nothrow' without saying where it is from, and not every C++ library brings it along.
#pragma once

#include <new>

#include_next "dxc/Support/Global.h"
