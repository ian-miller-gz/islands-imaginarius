// SPDX-License-Identifier: AGPL-3.0-or-later
#include "handles.hpp"

#include <island/graphics/text/text.hpp>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Whole LATEST = 990;
Flag stands = false, asked = false;

void turned() {
  if (::stands && !::asked) WIRE::hide(HANDLES::NAME);
  ::stands = ::asked;
  ::asked = false;
}

const Flag filed = VIEWS::offer(
  Turn{
    .name = HANDLES::NAME, .stage = TURN, .rank = ::LATEST, .turn = ::turned});

}  // namespace

void PHOTO::VIEWS::HANDLES::show(Whole document, const Shown &shown) {
  ::asked = true;
  WIRE::hide(NAME);
  WIRE::show(document, NAME, pieces(shown));
  if (!shown.veil) return;
  WIRE::Corners corners;
  for (Whole one = 0; one < corners.size(); ++one)
    corners[one] = {
      Float(shown.box.corners[one].x), Float(shown.box.corners[one].y)};
  WIRE::veil(document, NAME, corners);
}

auto PHOTO::VIEWS::HANDLES::unit(Whole region) -> double {
  const VIEWPORT::Window window = VIEWPORTS::GET::window(region);
  const double wide = double(window.to.x) - double(window.from.x);
  const double screen = double(VIEWPORTS::GET::screen(region).w);
  if (wide <= 0 || screen <= 0) return 1;
  return double(GFX::TEXT::GET::scale()) * wide / screen;
}
