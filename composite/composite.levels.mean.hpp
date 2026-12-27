// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PHOTO::COMPOSITE {

struct Pair {
  const PICTURE::Colour *upper = nullptr, *lower = nullptr;
};

void meant(const Pair &pair, PICTURE::Colour *to);

void weighed(const Pair &pair, PICTURE::Colour *to);

}  // namespace PHOTO::COMPOSITE
