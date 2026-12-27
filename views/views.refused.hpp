// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::VIEWS::REFUSED {

auto suits(const String &id) -> Flag;

void raise(const String &id, const String &text);

}  // namespace PHOTO::VIEWS::REFUSED
