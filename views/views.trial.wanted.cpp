// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "views.trial.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::VIEWS;
using SURFACE::Sight;
using TRIAL::Bake;
using TRIAL::View;

constexpr Float SOON = 0.04f;
constexpr Whole COARSER = 2;

auto grown(const Window &window, Size size, Integer by) -> Window {
  const auto held = [&](Integer x, Integer y) {
    return Cell{
      std::clamp(x, Integer{0}, Integer(size.w)),
      std::clamp(y, Integer{0}, Integer(size.h))};
  };
  return {
    held(window.from.x - by, window.from.y - by),
    held(window.to.x + by, window.to.y + by)};
}

auto holds(const Window &one, const Window &other) -> Flag {
  return one.from.x <= other.from.x && one.from.y <= other.from.y &&
         one.to.x >= other.to.x && one.to.y >= other.to.y;
}

auto coarse(const Sight &sight, Size size, Whole by) -> Sight {
  const Integer block = Integer(Whole{1} << by);
  const auto &[from, to] = sight.window;
  const Window window{
    {from.x / block, from.y / block}, {to.x / block + 1, to.y / block + 1}};
  return {
    sight.document, sight.level + by,
    grown(window, COMPOSITE::halved(size, sight.level + by), 0)};
}

auto cost(const Sight &sight, Size size) -> Float {
  return TRIAL::rate() *
         Float(met(COMPOSITE::halved(size, sight.level), sight.window).size());
}

auto side(Bake bake, const Window &made) -> Bake {
  const Window &view = bake.view.window;
  Window both{
    {std::max(made.from.x, view.from.x), std::max(made.from.y, view.from.y)},
    {std::min(made.to.x, view.to.x), std::min(made.to.y, view.to.y)}};
  if (both.from.x >= both.to.x || both.from.y >= both.to.y) return bake;
  bake.joined = true;
  Window &part = bake.part.window;
  part = both;
  if (view.from.x < both.from.x)
    part = {{view.from.x, both.from.y}, {both.from.x, both.to.y}};
  else if (view.to.x > both.to.x)
    part = {{both.to.x, both.from.y}, {view.to.x, both.to.y}};
  else if (view.from.y < both.from.y)
    part = {{both.from.x, view.from.y}, {both.to.x, both.from.y}};
  else if (view.to.y > both.to.y)
    part = {{both.from.x, both.to.y}, {both.to.x, view.to.y}};
  bake.view.window = {
    {std::min(both.from.x, part.from.x), std::min(both.from.y, part.from.y)},
    {std::max(both.to.x, part.to.x), std::max(both.to.y, part.to.y)}};
  return bake;
}

}  // namespace

auto PHOTO::VIEWS::TRIAL::wanted(Whole region) -> std::optional<Bake> {
  const Standing &now = state();
  Sight sight = SURFACE::GET::sight(region);
  if (sight.document != now.document) return std::nullopt;
  const View &view = now.views[region];
  const Size size = now.before.size;
  const Flag fresh = view.asked == now.asked;
  const Flag level = view.covered.level == sight.level;
  if (fresh && level && ::holds(view.covered.window, sight.window))
    return std::nullopt;
  if (::cost(sight, size) <= ::SOON)
    sight.window = ::grown(
      sight.window, COMPOSITE::halved(size, sight.level), Integer(SIDE) / 2);
  else if (!fresh && sight.level + ::COARSER <= COMPOSITE::HALVES)
    sight = ::coarse(sight, size, ::COARSER);
  const Bake bake{
    .region = region, .asked = now.asked, .part = sight, .view = sight};
  if (!fresh || !level || now.want->kept) return bake;
  return ::side(bake, view.covered.window);
}
