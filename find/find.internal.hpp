// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "find.hpp"

namespace PHOTO::FIND {

auto folded(const String &text) -> String;

auto spellings(const String &sought) -> Vector<String>;

auto score(const Entry &entry, const Vector<String> &spellings) -> Whole;

}  // namespace PHOTO::FIND
