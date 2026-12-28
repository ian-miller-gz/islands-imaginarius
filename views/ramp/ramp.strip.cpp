// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Whole WIDE = 256;
constexpr Float SQUARE = 5.0f, FULL = 255.0f;

struct Strip {
  Whole plate = 0;
  SHEET::Values drawn;
};
Map<String, Strip> strips;

auto rows(const RAMP::Ramp &ramp) -> Vector<Byte> {
  const RAMP::Ramp stands = RECIPE::STOPS::sorted(ramp);
  Vector<Byte> bytes;
  for (Whole at = 0; at < ::WIDE; ++at) {
    const Float place = 100.0f * Float(at) / Float(::WIDE - 1);
    const auto [red, green, blue] = RECIPE::STOPS::colour(stands, place);
    const Float alpha = RECIPE::STOPS::opacity(stands, place) / 100.0f;
    for (const Float one : {red, green, blue, alpha})
      bytes.push_back(Byte(std::llround(one * ::FULL)));
  }
  return bytes;
}

auto whole(const GFX::Viewport &place) -> SURFACE::Rectangle {
  const auto &[x, y, w, h] = place;
  return {std::round(x), std::round(y), std::round(w), std::round(h)};
}

auto plate(const String &key, const RAMP::Ramp &ramp) -> Whole {
  Strip &strip = ::strips[key];
  SHEET::Values values;
  RECIPE::STOPS::put(values, 0, ramp);
  if (strip.plate == 0) strip = {PLATE::create({::WIDE, 1}), {}};
  if (values == strip.drawn) return strip.plate;
  PLATE::write(strip.plate, {0, 0}, {::WIDE, 1}, ::rows(ramp));
  strip.drawn = std::move(values);
  return strip.plate;
}

const Flag filed =
  FACE::offer(FACE::Stay{.name = "ramp.strips", .left = [] {
                           for (const auto &[key, strip] : ::strips)
                             PLATE::destroy(strip.plate);
                           ::strips.clear();
                         }});

}  // namespace

void PHOTO::VIEWS::RAMP::lay(
  const String &key, const Ramp &ramp, const GFX::Viewport &place,
  GFX::Pass &pass, const GFX::Viewport &seen) {
  if (place.w <= 0.0f || place.h <= 0.0f || ramp.stops.empty()) return;
  const SURFACE::Rectangle to = ::whole(place);
  const Float scale = ROOM::placed({0.0f, 0.0f, 1.0f, 1.0f}).w;
  PLATE::lay(
    ::plate(key, ramp),
    {.from = {0.0f, 0.0f, Float(::WIDE), 1.0f},
     .to = to,
     .crop = seen.w > 0.0f ? ::whole(seen) : to,
     .square = std::round(::SQUARE * scale),
     .smooth = true},
    pass);
}
