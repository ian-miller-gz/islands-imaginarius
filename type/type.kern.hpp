// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "type.fonts.hpp"

namespace PHOTO::FONTS::KERN {

using Lookups = Vector<Vector<Whole>>;

auto lookups(const Vector<Byte> &bytes, Whole table) -> Lookups;

auto between(
  const Vector<Byte> &bytes, const Lookups &lookups, Whole from, Whole to)
  -> Integer;

auto covered(const Vector<Byte> &bytes, Whole table, Whole glyph) -> Whole;

auto grouped(const Vector<Byte> &bytes, Whole table, Whole glyph) -> Whole;

}  // namespace PHOTO::FONTS::KERN
