// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "export.format.hpp"
#include "export.png.hpp"

namespace PHOTO::EXPORT::PNG {

void number(Vector<Byte> &bytes, Whole value);

void chunk(Vector<Byte> &file, STRING::Hot name, const Vector<Byte> &bytes);

enum Kind { RGB = 2, INDEXED = 3, RGBA = 6 };

void headed(Vector<Byte> &file, PICTURE::Size size, Kind kind);

void coloured(Vector<Byte> &file, const Vector<PICTURE::Colour> &all);

auto head(const EXPORT::Look &look, Kind kind) -> Vector<Byte>;

auto tail(const Vector<DEFLATE::Piece> &pieces) -> Vector<Byte>;

auto indexed(
  const PICTURE::Colour *row, Whole wide, const Vector<PICTURE::Colour> &all)
  -> Vector<Byte>;

}  // namespace PHOTO::EXPORT::PNG
