// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../picture.hpp"
#include "../../type.hpp"

namespace PHOTO::VIEWS::TYPING {

auto sampled(
  const FONTS::Face &face, const String &words, PICTURE::Size size,
  double scale) -> Vector<Byte>;

}  // namespace PHOTO::VIEWS::TYPING
