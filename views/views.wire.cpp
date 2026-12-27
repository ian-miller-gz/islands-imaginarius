// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.wire.lay.hpp"

#include <utility>

#include "../session.hpp"
#include "views.texture.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot NAME = "wire";
constexpr Whole OVER = 10;

void closed(Whole document) {
  std::erase_if(WIRE::standing(), [document](const auto &row) {
    return row.second.document == document;
  });
}

auto taken(Whole document, STRING::Hot whose) -> WIRE::Standing & {
  WIRE::Standing &one = WIRE::standing()[whose];
  if (one.document != document) one = {.document = document};
  return one;
}

const Flag filed =
  SURFACE::offer({.name = ::NAME, .rank = ::OVER, .lay = WIRE::lay}) &&
  SESSION::DOCUMENTS::offer({.name = ::NAME, .closed = ::closed});

}  // namespace

auto PHOTO::VIEWS::WIRE::standing() -> Map<String, Standing> & {
  static Map<String, Standing> rows;
  return rows;
}

void PHOTO::VIEWS::WIRE::show(
  Whole document, STRING::Hot whose, Vector<Piece> pieces) {
  ::taken(document, whose).pieces = std::move(pieces);
}

void PHOTO::VIEWS::WIRE::veil(
  Whole document, STRING::Hot whose, const Corners &corners) {
  ::taken(document, whose).veil = corners;
}

void PHOTO::VIEWS::WIRE::hide(STRING::Hot whose) { standing().erase(whose); }

auto PHOTO::VIEWS::WIRE::blank() -> GFX::Handle & {
  static GFX::Handle texture = GFX::NONE;
  if (texture == GFX::NONE) texture = TEXTURE::create({1, 1});
  return texture;
}

void PHOTO::VIEWS::WIRE::close() {
  standing().clear();
  blank() = GFX::NONE;
}
