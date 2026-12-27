// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/graphics/text/text.hpp>
#include <island/graphics/windows.hpp>
#include <common/unicode.hpp>

#include "../cartridge.hpp"
#include "views.room.hpp"

namespace {
using namespace PHOTO;

constexpr STRING::Hot DOTS = "…";

void shortened(String &text) {
  Whole last = text.size();
  if (last == 0) return;
  UNICODE::rewind(text, last);
  text.resize(last);
}

}  // namespace

auto PHOTO::VIEWS::ROOM::placed(const Box &box) -> GFX::Viewport {
  const Float scale = GFX::TEXT::GET::scale();
  return {box.x * scale, box.y * scale, box.w * scale, box.h * scale};
}

auto PHOTO::VIEWS::ROOM::boxed(const GFX::Viewport &viewport) -> Box {
  const Float scale = GFX::TEXT::GET::scale();
  return {
    viewport.x / scale, viewport.y / scale, viewport.w / scale,
    viewport.h / scale};
}

auto PHOTO::VIEWS::ROOM::wide(const String &text, Float size) -> Float {
  return Float(UNICODE::columns(text)) *
         GFX::TEXT::GET::advance(size / GFX::TEXT::EM);
}

auto PHOTO::VIEWS::ROOM::cut(const String &text, Float size, Float room)
  -> String {
  if (wide(text, size) <= room) return text;
  String kept = text;
  while (!kept.empty() && wide(kept + ::DOTS, size) > room) ::shortened(kept);
  return kept + ::DOTS;
}

auto PHOTO::VIEWS::ROOM::GET::window() -> Box {
  return boxed(GFX::WINDOWS::MAIN::viewport());
}
