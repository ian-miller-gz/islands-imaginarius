// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "pick.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PHOTO::PALETTE::Channel;
using PHOTO::PALETTE::Colour;
using SURFACE::Look;

constexpr Float OUTER = 28.0f, INNER = 18.0f, HALF = 32.0f;
constexpr Float FULL = Float(PHOTO::PALETTE::WHOLE);
constexpr Whole BYTES = 4;
constexpr Colour GREY = {128, 128, 128, PHOTO::PALETTE::WHOLE};

struct Drawn {
  Whole plate = 0, side = 0;
  Colour now, old;
};
Drawn drawn;

auto shared(Float distance, Float inner, Float outer) -> Float {
  const Float within = std::min(outer - distance, distance - inner) + 0.5f;
  return std::clamp(within, 0.0f, 1.0f);
}

auto inked(Float distance, Colour colour) -> Colour {
  const Float whole = ::shared(distance, ::INNER - 1.0f, ::OUTER + 1.0f);
  const Float band = ::shared(distance, ::INNER, ::OUTER);
  const auto mixed = [band](Channel one, Channel other) {
    return Channel(Float(one) * band + Float(other) * (1.0f - band) + 0.5f);
  };
  return {
    mixed(colour.red, ::GREY.red), mixed(colour.green, ::GREY.green),
    mixed(colour.blue, ::GREY.blue), Channel(whole * ::FULL + 0.5f)};
}

auto rows(Whole side, Colour now, Colour old) -> Vector<Byte> {
  Vector<Byte> bytes;
  bytes.reserve(side * side * ::BYTES);
  const Float unit = 2.0f * ::HALF / Float(side);
  for (Whole place = 0; place < side * side; ++place) {
    const Float x = (Float(place % side) + 0.5f) * unit - ::HALF;
    const Float y = (Float(place / side) + 0.5f) * unit - ::HALF;
    const Colour ink = ::inked(std::hypot(x, y), y < 0.0f ? now : old);
    for (const Channel part : {ink.red, ink.green, ink.blue, ink.alpha})
      bytes.push_back(Byte(part));
  }
  return bytes;
}

auto plate(Whole side, const PICK::GET::Ring &ring) -> Whole {
  Drawn &last = ::drawn;
  if (last.side != side) {
    PLATE::destroy(last.plate);
    last = {.plate = PLATE::create({side, side}), .side = side};
  } else if (last.now == ring.now && last.old == ring.old) {
    return last.plate;
  }
  last.now = ring.now;
  last.old = ring.old;
  PLATE::write(
    last.plate, {0, 0}, {side, side}, ::rows(side, ring.now, ring.old));
  return last.plate;
}

void laid(Whole region, const Look &look, GFX::Pass &pass) {
  const PICK::GET::Ring ring = PICK::GET::ring();
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  if (!ring.stands || hover.region != region) return;
  const Float scale = ROOM::placed({0.0f, 0.0f, 1.0f, 1.0f}).w;
  const Whole side = Whole(std::ceil(2.0f * ::HALF * scale));
  const Float wide = Float(side), half = wide / 2.0f;
  const Float x = std::round(look.left + hover.at.x * look.scale - half);
  const Float y = std::round(look.top + hover.at.y * look.scale - half);
  PLATE::lay(
    ::plate(side, ring),
    {.from = {0.0f, 0.0f, wide, wide},
     .to = {x, y, wide, wide},
     .crop = look.crop},
    pass);
}

const Flag filed = SURFACE::offer(
  {.name = "pick.ring", .rank = 90, .lay = ::laid});

}  // namespace
