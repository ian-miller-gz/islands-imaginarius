// SPDX-License-Identifier: AGPL-3.0-or-later
#include "brush.tips.hpp"

#include <cmath>
#include <numbers>

namespace {
using namespace PHOTO;
using VIEWS::BRUSH::Ready;
using TOOLS::STROKE::Place;
using TOOLS::STROKE::Tip;

constexpr Whole PLACES = 24, DABS = 3;
constexpr Float FULL = 100.0f;
constexpr Whole BYTES = 4;

constexpr std::array<Ready, 12> READY = {
  {{"soft", {.size = 30}},
   {"hard", {.size = 30, .hardness = 100}},
   {"medium", {.size = 60, .hardness = 50}},
   {"wide", {.size = 200}},
   {"disc", {.size = 200, .hardness = 100}},
   {"air", {.size = 400}},
   {"fine", {.size = 3, .hardness = 100}},
   {"ink", {.size = 8, .hardness = 100}},
   {"flat", {.size = 40, .hardness = 100, .roundness = 25}},
   {"pen", {.size = 24, .hardness = 100, .angle = 45, .roundness = 20}},
   {"blade", {.size = 80, .angle = 45, .roundness = 40}},
   {"dots", {.size = 20, .hardness = 100, .spacing = 150}}}};

auto laid(PICTURE::Size size, const Tip &tip, const Vector<Place> &places)
  -> PICTURE::Cover {
  TOOLS::STROKE::Trail trail = TOOLS::STROKE::begin(size, tip, ::FULL);
  for (const Place &place : places) TOOLS::STROKE::reach(trail, place);
  for (const Whole tile : trail.stale)
    TOOLS::STROKE::cover(
      *trail.grounds.at(tile), trail.tip, PICTURE::corner(size, tile));
  return TOOLS::STROKE::covered(trail);
}

}  // namespace

auto PHOTO::VIEWS::BRUSH::ready() -> const std::array<Ready, 12> & {
  return ::READY;
}

auto PHOTO::VIEWS::BRUSH::sampled(PICTURE::Size size, const Tip &tip)
  -> PICTURE::Cover {
  const Float wide = Float(size.w), deep = Float(size.h);
  const Float edge = std::min(tip.size / 2.0f + 2.0f, deep / 2.0f);
  const Float high = std::max(deep / 2.0f - edge, deep / 8.0f);
  Vector<Place> places;
  for (Whole each = 0; each <= ::PLACES; ++each) {
    const Float along = Float(each) / Float(::PLACES);
    const Float turn = along * 2.0f * std::numbers::pi_v<Float>;
    places.push_back(
      {deep / 2.0f + along * (wide - deep),
       deep / 2.0f + high * std::sin(turn)});
  }
  return ::laid(size, tip, places);
}

auto PHOTO::VIEWS::BRUSH::dabbed(PICTURE::Size size, const Tip &tip)
  -> PICTURE::Cover {
  const Float x = Float(size.w) / 2.0f, y = Float(size.h) / 2.0f;
  if (tip.spacing <= ::FULL) return ::laid(size, tip, {{x, y}});
  Tip small = tip;
  small.size = tip.size / Float(::DABS);
  const Float apart = small.size * tip.spacing / ::FULL;
  return ::laid(size, small, {{x - apart, y}, {x + apart + 1.0f, y}});
}

void PHOTO::VIEWS::BRUSH::inked(
  Vector<Byte> &rows, Whole wide, Whole x, Whole y, const PICTURE::Cover &cover,
  PHOTO::PALETTE::Colour ink) {
  const auto [w, h] = cover.size;
  for (Whole each = 0; each < w * h; ++each) {
    const PICTURE::Cell cell = {Integer(each % w), Integer(each / w)};
    Byte *at = &rows[((y + each / w) * wide + x + each % w) * ::BYTES];
    at[0] = Byte(ink.red);
    at[1] = Byte(ink.green);
    at[2] = Byte(ink.blue);
    at[3] = Byte(PICTURE::coverage(cover, cell));
  }
}
