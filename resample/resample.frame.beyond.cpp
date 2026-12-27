// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "resample.frame.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto sized(const Window &window) -> Size {
  return {
    Whole(window.to.x - window.from.x), Whole(window.to.y - window.from.y)};
}

auto around(const Corners &corners) -> Window {
  const auto [west, east] = std::ranges::minmax(corners, {}, &Spot::x);
  const auto [north, south] = std::ranges::minmax(corners, {}, &Spot::y);
  const auto least = [](double at) { return Integer(std::floor(at + 1e-6)); };
  const auto most = [](double at) { return Integer(std::ceil(at - 1e-6)); };
  return {{least(west.x), least(north.y)}, {most(east.x), most(south.y)}};
}

}  // namespace

auto PHOTO::RESAMPLE::FRAMES::spread(
  const Layer &layer, const Want &want, const WORK::Share &share) -> Layer {
  const Window all = BEYOND::window(layer);
  const Window made = BEYOND::room(::around(corners(want.lie, all)), want.size);
  Picture wide;
  wide.size = ::sized(all);
  wide.aimed = layer.number;
  wide.layers = {BEYOND::wide(layer, all)};
  Want far = want;
  far.size = ::sized(made);
  far.lie = times(
    shift({-double(made.from.x), -double(made.from.y)}),
    times(want.lie, shift({double(all.from.x), double(all.from.y)})));
  const Edit laid = framed(wide, {}, far, "", share);
  return BEYOND::narrow(laid.after.layers.front(), made, want.size);
}
