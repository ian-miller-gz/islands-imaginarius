// SPDX-License-Identifier: AGPL-3.0-or-later
#include "values.curves.hand.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS::VALUES;
using CURVES::Hold, CURVES::Knot, CURVES::Knots, CURVES::Stroke;
namespace CURVE = RECIPE::CURVE;

constexpr Whole FULL = 255;

auto whole(const Knot &place) -> Knot {
  return {std::round(place.in), std::round(place.out)};
}

auto inner(const Knots &knots, Whole knot) -> Flag {
  return knot > 0 && knot + 1 < knots.size();
}

auto met(const Knots &now, const Stroke &stroke) -> Knot {
  const CURVE::Spline line = CURVE::spline(now);
  Knot best = stroke.at;
  Float least = stroke.reach;
  for (Whole in = 0; in <= ::FULL; ++in) {
    const Knot one{Float(in), CURVE::at(line, Float(in))};
    const Float far =
      std::hypot(one.in - stroke.at.in, one.out - stroke.at.out);
    if (far > least) continue;
    least = far;
    best = one;
  }
  return ::whole(best);
}

auto beside(const Knots &knots, Float in) -> Whole {
  const auto at = std::ranges::min_element(
    knots, {}, [in](const Knot &knot) { return std::abs(knot.in - in); });
  return Whole(at - knots.begin());
}

void taken(Hold &hold, const Knots &now, const Stroke &stroke) {
  hold = {.stands = true, .from = now};
  hold.taken = CURVE::near(now, stroke.at, stroke.reach);
  if (hold.taken == NONE) {
    const Knot place = ::met(now, stroke);
    hold.from = CURVE::added(now, place);
    hold.taken = ::beside(hold.from, place.in);
    hold.full = hold.from == now && now[hold.taken] != place;
  }
  if (hold.full) return void(hold = {.full = true});
  const Knot &knot = hold.from[hold.taken];
  hold.beside = {stroke.at.in - knot.in, stroke.at.out - knot.out};
}

auto outside(const Stroke &stroke) -> Flag {
  const auto &[in, out] = stroke.at;
  const Float most = Float(::FULL) + stroke.room;
  return in < -stroke.room || out < -stroke.room || in > most || out > most;
}

auto carried(const Hold &hold, const Knot &at) -> Knots {
  const Knot place =
    ::whole({at.in - hold.beside.in, at.out - hold.beside.out});
  return place == ::whole(hold.from[hold.taken])
           ? hold.from
           : CURVE::moved(hold.from, hold.taken, place);
}

}  // namespace

auto PHOTO::VIEWS::VALUES::CURVES::drawn(
  Hold &hold, const Knots &now, const Stroke &stroke) -> Knots {
  hold.full = false;
  if (stroke.pressed && now.size() > 1) ::taken(hold, now, stroke);
  if (!hold.stands) return now;
  const Flag away = ::outside(stroke) && ::inner(hold.from, hold.taken);
  Knots made =
    away ? CURVE::without(hold.from, hold.taken) : ::carried(hold, stroke.at);
  hold.knot = away ? NONE : hold.taken;
  hold.turned = hold.turned || made != now;
  hold.stands = !stroke.lifted;
  return made;
}

auto PHOTO::VIEWS::VALUES::CURVES::thrown(Hold &hold, const Knots &now)
  -> Knots {
  if (!::inner(now, hold.knot)) return now;
  return CURVE::without(now, std::exchange(hold.knot, NONE));
}
