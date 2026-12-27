// SPDX-License-Identifier: AGPL-3.0-or-later
#include "psd.recipe.gradientmap.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;
using namespace PHOTO::PSD::GRADIENT;
using RECIPE::STOPS::Ramp;

constexpr Whole NEWEST = 3, MOST = 64;
constexpr STRING::Hot CLASSIC = "Gcls";

auto counted(Body &body) -> Whole {
  const Whole count = whole(body, 2);
  if (count == 0 || count > MOST) refuse(body);
  return body.good ? count : 0;
}

void coloured(Body &body, Ramp &ramp, Flag &even) {
  for (Whole left = ::counted(body); left > 0; --left) {
    RECIPE::STOPS::Stop stop{.place = Float(whole(body, 4)) / WAY};
    even = whole(body, 4) == MIDDLE && even;
    if (whole(body, 2) != 0) refuse(body);
    for (Float *one : {&stop.colour.red, &stop.colour.green, &stop.colour.blue})
      *one = Float(whole(body, 2)) / DEEP;
    static_cast<void>(whole(body, 4));
    ramp.stops.push_back(stop);
  }
}

void veiled(Body &body, Ramp &ramp, Flag &even) {
  for (Whole left = ::counted(body); left > 0; --left) {
    const Float place = Float(whole(body, 4)) / WAY;
    even = whole(body, 4) == MIDDLE && even;
    ramp.veils.push_back({place, Float(whole(body, 2)) / GRADIENT::VEIL});
  }
}

}  // namespace

auto PHOTO::PSD::GRADIENT::made(Body body) -> Taken {
  const Whole version = whole(body, 2);
  Numbers all = numbers("gradientmap");
  if (version == 0 || version > NEWEST || all.row == nullptr) return {};
  set(all, "reverse", whole(body, 1) != 0 ? 1 : 0);
  set(all, "dither", whole(body, 1) != 0 ? 1 : 0);
  Flag even = version < NEWEST || text(body, 4) == CLASSIC;
  static_cast<void>(wide(body));
  Ramp ramp;
  ::coloured(body, ramp, even);
  ::veiled(body, ramp, even);
  if (!body.good) return {};
  RECIPE::STOPS::put(all.values, placed(all), ramp);
  return {PSD::made(std::move(all)), !even};
}
