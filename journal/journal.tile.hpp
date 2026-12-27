// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "journal.bytes.hpp"

namespace PHOTO::JOURNAL {

enum Way { ONE, OWN, PLAIN, FINE };

constexpr Whole DEEP = sizeof(PICTURE::Colour);
constexpr Whole PLACES = PICTURE::SIDE * PICTURE::SIDE;

void tile(Bytes &out, const PICTURE::Pixels &pixels);

auto tile(BYTES::Body &body) -> PICTURE::Tile;

void shade(Bytes &out, const PICTURE::Cells &cells);

auto shade(BYTES::Body &body) -> PICTURE::Shade;

void runs(Bytes &out, const Byte *bytes, Whole count);

void runs(BYTES::Body &body, Byte *bytes, Whole count);

}  // namespace PHOTO::JOURNAL
