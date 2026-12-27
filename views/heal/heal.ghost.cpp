// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <utility>

#include "heal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TOOLS::STROKE::Tip;

constexpr STRING::Hot NAME = "heal.ghost";
constexpr Float LEAST = 6.0f, MOST = 512.0f;

struct Drawn {
  Whole plate = 0, side = 0, generation = 0;
  Tip tip;
  VIEWPORT::Point at;
  PICTURE::Cell by;
  TOOLS::CLONE::Sample sample = TOOLS::CLONE::CURRENT;
  Vector<PICTURE::Channel> stamp;
};
Drawn drawn;

auto alike(const Tip &one, const Tip &other) -> Flag {
  return one.size == other.size && one.hardness == other.hardness &&
         one.angle == other.angle && one.roundness == other.roundness;
}

void seated(const Tip &tip, Whole side) {
  if (::drawn.side == side && ::alike(::drawn.tip, tip)) return;
  if (::drawn.side != side) {
    PLATE::destroy(::drawn.plate);
    ::drawn.plate = PLATE::create({side, side});
  }
  ::drawn.side = side;
  ::drawn.tip = tip;
  ::drawn.stamp = TOOLS::CLONE::stamped(tip, side);
  ::drawn.generation = NONE;
}

void followed(const PRESS::GET::Hover &hover) {
  const PICTURE::Cell by =
    SOURCE::GET::by(hover.document, hover.at, HEAL::aligned());
  const Whole generation = SOURCE::GET::generation();
  const TOOLS::CLONE::Sample sample = HEAL::sample();
  if (
    ::drawn.generation == generation && ::drawn.at == hover.at &&
    ::drawn.by == by && ::drawn.sample == sample)
    return;
  ::drawn.generation = generation;
  ::drawn.at = hover.at;
  ::drawn.by = by;
  ::drawn.sample = sample;
  const Whole side = ::drawn.side;
  const TOOLS::CLONE::Look look{hover.at, ::drawn.tip.size, side};
  const TOOLS::CLONE::From from = HEAL::read(hover.document, look, by);
  PLATE::write(
    ::drawn.plate, {0, 0}, {side, side},
    TOOLS::CLONE::looked(from, look, ::drawn.stamp));
}

auto pointed(const PRESS::GET::Hover &hover, Whole region) -> Flag {
  return hover.over && hover.region == region && HEAL::sourced() &&
         SOURCE::GET::chosen().document != 0 && PRESS::GET::rank() == NONE &&
         !STROKE::GET::standing() && !SIZING::GET::standing() &&
         !OUTLINE::TIP::GET::veiled(hover.document);
}

void laid(Whole region, const SURFACE::Look &look, GFX::Pass &pass) {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  if (!::pointed(hover, region)) return;
  const Tip tip = STROKE::GET::tip();
  const Float wide = tip.size * look.scale;
  if (wide < ::LEAST) return;
  ::seated(tip, Whole(std::ceil(std::min(wide, ::MOST))));
  ::followed(hover);
  const Float side = Float(::drawn.side);
  PLATE::lay(
    ::drawn.plate,
    {.from = {0.0f, 0.0f, side, side},
     .to =
       {look.left + hover.at.x * look.scale - wide / 2.0f,
        look.top + hover.at.y * look.scale - wide / 2.0f, wide, wide},
     .crop = look.crop,
     .smooth = true},
    pass);
}

const Flag filed = SURFACE::offer({.name = ::NAME, .rank = 5, .lay = ::laid});

}  // namespace
