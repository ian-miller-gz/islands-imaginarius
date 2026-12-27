// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "export.format.hpp"

namespace PHOTO::EXPORT::JPEG {

constexpr Whole WIDEST = 16384;
constexpr Whole FINE = 60;

struct Tables {
  std::array<Byte, 64> light, tint;
};

auto tables(Whole quality) -> Tables;

auto head(const Look &look, const Tables &tables, Flag halved) -> Vector<Byte>;

auto row(
  const Look &look, const Tables &tables, Flag halved,
  const PICTURE::Colour *from, Whole rows, Whole number) -> Vector<Byte>;

}  // namespace PHOTO::EXPORT::JPEG
