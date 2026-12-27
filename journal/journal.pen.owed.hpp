// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "journal.pen.hpp"

namespace PHOTO::JOURNAL::PARTS {

auto owed(Pen &pen, Bytes &out, Whole count, const Share *share) -> Flag;

}  // namespace PHOTO::JOURNAL::PARTS
