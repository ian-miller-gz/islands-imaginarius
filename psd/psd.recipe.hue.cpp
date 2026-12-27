// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "psd.rule.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole RANGES = 6, NUMBERS = 3, VERSION = 2, SIDES = 4;
constexpr STRING::Hot FIELDS[NUMBERS] = {"hue", "saturation", "lightness"};
constexpr Integer ROUND = 360, HALF = 180, SIXTH = 60;
constexpr Integer NEAR[SIDES] = {-45, -15, 15, 45};
constexpr Float TINT = 25, FULL = 100;

auto tinted(Float ours) -> Float {
  return TINT + ours * (ours > 0 ? FULL - TINT : TINT) / FULL;
}
auto rested(Float stated) -> Float {
  const Float over = stated - TINT;
  return over * FULL / (over > 0 ? FULL - TINT : TINT);
}

auto side(Whole range, Whole at) -> Integer {
  return (Integer(range) * SIXTH + NEAR[at] + ROUND) % ROUND;
}

void set(Numbers &all, Body &body, Whole page) {
  for (const STRING::Hot field : FIELDS)
    PSD::set(all, field, Float(integer(body, 2)), page);
}

auto told(const PICTURE::Recipe &recipe) -> Vector<Block> {
  Block block{.key = "hue2", .body = {}};
  const Flag tints = PSD::told(recipe, "colourize") != 0;
  put(block.body, VERSION, 2);
  put(block.body, tints ? 1 : 0, 1);
  put(block.body, 0, 1);
  const Integer hue = Integer(PSD::told(recipe, "hue"));
  put(block.body, tints ? (hue + ROUND) % ROUND : 0, 2);
  const Float saturation = ::tinted(RECIPE::told(recipe, "saturation"));
  put(block.body, std::llround(tints ? saturation : TINT), 2);
  put(block.body, tints ? PSD::told(recipe, "lightness") : 0, 2);
  for (Whole page = 0; page <= RANGES; ++page) {
    for (Whole at = 0; page > 0 && at < SIDES; ++at)
      put(block.body, ::side(page - 1, at), 2);
    for (const STRING::Hot field : FIELDS)
      put(
        block.body, tints && page == 0 ? 0 : PSD::told(recipe, field, page), 2);
  }
  return {block};
}

auto made(Body body) -> Taken {
  if (whole(body, 2) != VERSION) return {};
  const Flag tints = whole(body, 2) >> 8 != 0;
  const Integer hue = integer(body, 2), saturation = integer(body, 2);
  const Integer lightness = integer(body, 2);
  Numbers all = numbers("hue");
  Taken taken;
  ::set(all, body, 0);
  for (Whole range = 0; range < RANGES; ++range) {
    for (Whole at = 0; at < SIDES; ++at)
      taken.near = integer(body, 2) % ROUND != ::side(range, at) || taken.near;
    ::set(all, body, range + 1);
  }
  if (tints) {
    PSD::set(all, "colourize", 1);
    PSD::set(all, "hue", Float(hue > HALF ? hue - ROUND : hue));
    PSD::set(all, "saturation", ::rested(Float(saturation)));
    PSD::set(all, "lightness", Float(lightness));
  }
  if (body.good) taken.rule = made(std::move(all));
  return taken;
}

const Flag filed = offer({"hue", "hue2", ::told, ::made});

}  // namespace
