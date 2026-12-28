// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "layers.marks.hpp"
#include "layers.thumbs.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot STYLE = "selected";
constexpr Float BESIDE = 0.5f;

auto plate(GUI::Handle page) -> Whole {
  static Whole made = 0, dress = NONE;
  if (made == 0) made = PLATE::create({1, 1});
  if (std::exchange(dress, FACE::GET::turns()) == FACE::GET::turns())
    return made;
  const GFX::Color one = GUI::GET::style(page, ::STYLE).color;
  const auto texel = [](Float part) {
    return Byte(std::llround(part * 255.0f));
  };
  PLATE::write(
    made, {0, 0}, {1, 1},
    {texel(one.r), texel(one.g), texel(one.b), texel(one.a)});
  return made;
}

}  // namespace

void PHOTO::VIEWS::LAYERS::tinted(GFX::Pass &pass, const ROOM::Box &list) {
  const GUI::Handle page = GET::page();
  const PICTURE::Picture &picture = LAYERS::shown();
  const Float step = GUI::GET::pitch(page, LIST) + GUI::GET::pad(page, LIST);
  const auto crop = THUMBS::squared(ROOM::placed(list));
  Float down = list.y;
  for (const PICTURE::TREE::Line &line : THUMBS::showing()) {
    const Flag aims = line.layer == aimed(picture);
    if (aims || picked(picture, line.layer))
      PLATE::lay(
        ::plate(page),
        {.from = {0.0f, 0.0f, 1.0f, 1.0f},
         .to = THUMBS::squared(ROOM::placed({list.x, down, list.w, step})),
         .crop = crop,
         .strength = aims ? 1.0f : ::BESIDE},
        pass);
    down += step;
  }
}

auto PHOTO::VIEWS::LAYERS::THUMBS::squared(const GFX::Viewport &viewport)
  -> SURFACE::Rectangle {
  return {
    std::round(viewport.x), std::round(viewport.y), std::round(viewport.w),
    std::round(viewport.h)};
}
