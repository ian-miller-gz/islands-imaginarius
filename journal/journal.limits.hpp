// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <limits>

#include "../history.hpp"
#include "journal.hpp"

namespace PHOTO::JOURNAL::LIMIT {

constexpr Whole NUMBER = std::numeric_limits<Whole>::max();
constexpr Integer TIME = std::numeric_limits<Integer>::max() / 2;
constexpr Whole NAME = Whole{1} << 12;
constexpr Whole PATH = Whole{1} << 14;
constexpr Integer FAR = Integer{1} << 30;
constexpr Whole SCALE = 8, QUARTERS = 3;
constexpr Whole WIDE = 4;
constexpr Whole ACT = 64;
constexpr Whole VALUES = Whole{1} << 16;
constexpr Whole WORDS = 64, WORD = Whole{1} << 20;
constexpr Whole EFFECTS = 64;
constexpr Whole GUIDES = 4096, SAVED = 256;
constexpr Whole ROOM = 2 * HISTORY::ROOM;

}  // namespace PHOTO::JOURNAL::LIMIT
