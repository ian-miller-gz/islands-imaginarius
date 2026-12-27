// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "tools.liquify.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::LIQUIFY;

constexpr Integer SIDE = PICTURE::SIDE;

auto moves(const Knot &knot) -> Flag {
  const auto moved = [](Float at) { return at != 0.0f; };
  return knot && (std::ranges::any_of(knot->x, moved) ||
                  std::ranges::any_of(knot->y, moved));
}

auto apart(const PICTURE::Window &one, const PICTURE::Window &other) -> Flag {
  return one.to.x <= other.from.x || other.to.x <= one.from.x ||
         one.to.y <= other.from.y || other.to.y <= one.from.y;
}

auto reached(PICTURE::Cell knot) -> PICTURE::Window {
  constexpr Integer pitch = PITCH;
  return {
    {knot.x * ::SIDE - pitch, knot.y * ::SIDE - pitch},
    {(knot.x + 1) * ::SIDE, (knot.y + 1) * ::SIDE}};
}

auto windows(const Mesh &mesh) -> Vector<PICTURE::Window> {
  Vector<PICTURE::Window> made;
  const Integer row = Integer(across(mesh));
  for (Integer at = 0; at < Integer(mesh.knots.size()); ++at)
    if (::moves(mesh.knots[Whole(at)]))
      made.push_back(::reached({at % row, at / row}));
  return made;
}

}  // namespace

auto PHOTO::TOOLS::LIQUIFY::touched(const Mesh &mesh) -> PICTURE::Window {
  const Vector<PICTURE::Window> all = ::windows(mesh);
  if (all.empty()) return {};
  PICTURE::Window sum = all.front();
  for (const auto &[from, to] : all) {
    sum.from = {std::min(sum.from.x, from.x), std::min(sum.from.y, from.y)};
    sum.to = {std::max(sum.to.x, to.x), std::max(sum.to.y, to.y)};
  }
  const auto [w, h] = mesh.size;
  return {
    {std::max<Integer>(sum.from.x, 0), std::max<Integer>(sum.from.y, 0)},
    {std::min(sum.to.x, Integer(w)), std::min(sum.to.y, Integer(h))}};
}

auto PHOTO::TOOLS::LIQUIFY::gather(const Mesh &mesh) -> RECIPE::Gather {
  const RECIPE::Gather warped =
    RECIPE::warped([mesh](RECIPE::Spot at) -> RECIPE::Spot {
      const Shift by = shift(mesh, at.x, at.y);
      return {at.x + by.x, at.y + by.y};
    });
  return [warped, all = ::windows(mesh)](
           RECIPE::Reader &from, RECIPE::Field &to) {
    const Flag rests = std::ranges::all_of(
      all, [&](const auto &one) { return ::apart(one, to.window); });
    if (rests) return RECIPE::read(from, 0, PICTURE::Window(to.window), to);
    warped(from, to);
  };
}
