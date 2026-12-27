// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.rim.hpp"

namespace {
Float taken = 0.0f;
}  // namespace

void PHOTO::VIEWS::RIM::set(Float deep) { ::taken = deep; }

auto PHOTO::VIEWS::RIM::GET::deep() -> Float { return ::taken; }
