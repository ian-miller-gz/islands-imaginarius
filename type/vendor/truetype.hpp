// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#pragma GCC system_header

#define STBTT_STATIC
#define STBTT_assert(held) static_cast<void>(0)
#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"
