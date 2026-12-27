// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "export.deflate.hpp"
#include "export.hpp"

namespace PHOTO::EXPORT::PNG {

constexpr Whole WIDEST = 16384;

auto filtered(
  const PICTURE::Colour *row, const PICTURE::Colour *above, Whole wide,
  Flag clear) -> Vector<Byte>;

}  // namespace PHOTO::EXPORT::PNG
