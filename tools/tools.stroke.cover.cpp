// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <utility>

#include "tools.stroke.form.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::STROKE;

constexpr Depth WHOLE = 65535;
constexpr std::uint32_t HALF = 32767;
constexpr Float CLEAR = 0.01f;

auto drowned(const Form &form, const Leg &leg, PICTURE::Cell corner) -> Flag {
  const Float core = TOOLS::STROKE::core(form) - ::CLEAR;
  if (leg.flow < 1.0f || core <= 0.0f) return false;
  constexpr Float LAST = Float(PICTURE::SIDE - 1);
  const Float x = Float(corner.x) + 0.5f, y = Float(corner.y) + 0.5f;
  return apart(leg, x, y) <= core && apart(leg, x + LAST, y) <= core &&
         apart(leg, x, y + LAST) <= core &&
         apart(leg, x + LAST, y + LAST) <= core;
}

auto full(const Plane &plane) -> Flag {
  Depth least = ::WHOLE;
  for (const Depth depth : plane) least = depth < least ? depth : least;
  return least == ::WHOLE;
}

}  // namespace

void PHOTO::TOOLS::STROKE::cover(
  Ground &ground, const Tip &tip, PICTURE::Cell corner) {
  const Vector<Leg> legs = std::exchange(ground.legs, {});
  if (ground.whole || legs.empty()) return;
  const Form form = STROKE::form(tip);
  const Flag fine = STROKE::fine(tip);
  for (const Leg &leg : legs) {
    if (!fine && ::drowned(form, leg, corner)) {
      ground.plane.fill(::WHOLE);
      break;
    }
    if (fine)
      dot(ground.plane, tip, leg, corner);
    else
      press(ground.plane, form, leg, corner);
  }
  ground.whole = ::full(ground.plane);
}

auto PHOTO::TOOLS::STROKE::shade(const Trail &trail, Whole tile)
  -> PICTURE::Shade {
  const auto found = trail.grounds.find(tile);
  if (found == trail.grounds.end()) return nullptr;
  if (found->second->whole) return PICTURE::whole();
  PICTURE::Cells cells;
  const Depth *depth = found->second->plane.data();
  for (PICTURE::Channel &cell : cells)
    cell = PICTURE::Channel((std::uint32_t(*depth++) * 255 + ::HALF) / ::WHOLE);
  return PICTURE::shade(cells);
}

auto PHOTO::TOOLS::STROKE::covered(const Trail &trail) -> PICTURE::Cover {
  Vector<PICTURE::Dab> dabs;
  for (const auto &[tile, ground] : trail.grounds)
    dabs.push_back({tile, shade(trail, tile)});
  return PICTURE::with({trail.size}, dabs);
}
