// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <memory>

#include "../cartridge.hpp"
#include "resample.look.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;

struct Desk {
  Look look;
  Block block;
  Dots dots;
};

template <class Plane>
auto sampled(
  Desk &desk, std::span<const Plane> from, const Places &places,
  Reading reading) -> Flag {
  const Look &look = desk.look;
  if (!gather(
        desk.block, from[look.level], look.window,
        within(look.box, from.front().size, look.level)))
    return false;
  sample(desk.block, look, places, reading, desk.dots);
  return true;
}

}  // namespace

auto PHOTO::RESAMPLE::read(
  Planes from, const Places &places, Reading reading,
  const PICTURE::Window &box) -> PICTURE::Tile {
  const auto held = std::make_unique_for_overwrite<Desk>();
  Desk &desk = *held;
  if (from.empty() || !from.front().table) return nullptr;
  look(desk.look, places, box, from.size());
  if (desk.look.empty) return nullptr;
  if (reading == PICTURE::NEAREST || desk.look.still)
    return near(from.front(), desk.look, places);
  return ::sampled(desk, from, places, reading) ? tile(desk.dots) : nullptr;
}

auto PHOTO::RESAMPLE::read(Planes from, const Places &places, Reading reading)
  -> PICTURE::Tile {
  if (from.empty()) return nullptr;
  return read(from, places, reading, PICTURE::window(from.front().size));
}

auto PHOTO::RESAMPLE::shade(Covers from, const Places &places, Reading reading)
  -> PICTURE::Shade {
  if (from.empty()) return PICTURE::whole();
  const auto held = std::make_unique_for_overwrite<Desk>();
  Desk &desk = *held;
  const PICTURE::Cover &full = from.front();
  const PICTURE::Window box = PICTURE::window(full.size);
  look(desk.look, places, box, from.size());
  if (desk.look.empty || !full.table)
    return PICTURE::shade({{1, 1}, full.rest, {}}, 0);
  if (reading == PICTURE::NEAREST || desk.look.still)
    return near(full, desk.look, places);
  if (!::sampled(desk, from, places, reading)) desk.dots.fill(Dot{});
  const Float rest = Float(full.rest) / PALETTE::WHOLE;
  for (Whole one = 0; one < desk.dots.size(); ++one)
    desk.dots[one][3] += (1 - desk.look.part[one]) * rest;
  return shade(desk.dots);
}
