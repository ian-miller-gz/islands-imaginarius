// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "views.surface.internal.hpp"
#include "views.texture.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SURFACE::Screen;

auto bytes(PICTURE::Size size) -> Whole {
  return size.w * size.h * sizeof(PICTURE::Colour);
}

void thinned(std::list<Screen> &screens, Whole more) {
  Whole sum = more;
  for (const Screen &screen : screens) sum += ::bytes(screen.size);
  while (sum > SURFACE::KEPT && !screens.empty()) {
    const auto oldest = std::ranges::min_element(screens, {}, &Screen::seen);
    if (oldest->seen == TEXTURE::GET::frame()) return;
    sum -= ::bytes(oldest->size);
    TEXTURE::retire(oldest->texture);
    screens.erase(oldest);
  }
}

auto created(Whole document, Whole level, Whole region, PICTURE::Size size)
  -> Screen {
  Screen screen;
  screen.document = document;
  screen.level = level;
  screen.region = region;
  screen.size = size;
  screen.laid.size = size;
  screen.tiles.resize(PICTURE::tiles(size));
  screen.texture = TEXTURE::create(size);
  return screen;
}

}  // namespace

auto PHOTO::VIEWS::SURFACE::screens() -> std::list<Screen> & {
  static std::list<Screen> kept;
  return kept;
}

auto PHOTO::VIEWS::SURFACE::screen(
  Whole document, Whole level, Whole region, PICTURE::Size size) -> Screen & {
  std::list<Screen> &kept = screens();
  auto held = std::ranges::find_if(kept, [&](const Screen &one) {
    return one.document == document && one.level == level &&
           one.region == region;
  });
  if (held != kept.end() && held->size != size) {
    TEXTURE::retire(held->texture);
    kept.erase(held);
    held = kept.end();
  }
  if (held == kept.end()) {
    ::thinned(kept, ::bytes(size));
    held = kept.insert(kept.end(), ::created(document, level, region, size));
  }
  held->seen = TEXTURE::GET::frame();
  return *held;
}

void PHOTO::VIEWS::SURFACE::drop(Whole document) {
  std::erase_if(screens(), [&](const Screen &screen) {
    if (screen.document != document) return false;
    TEXTURE::retire(screen.texture);
    return true;
  });
}
