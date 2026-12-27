// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.search.hpp"

namespace PHOTO::PICTURE::SEARCH {

auto matched(const Work &work, const Tile &read, Whole tile) -> Rows;

auto opened(Work &work, Whole tile) -> const Rows &;

auto ahead(Work &work, Whole tiles, const Share &share) -> Flag;

auto taken(Work &work, Whole tiles, const Share &share) -> Flag;

}  // namespace PHOTO::PICTURE::SEARCH
