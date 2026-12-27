// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.stops.hand.hpp"

#include <algorithm>
#include <cmath>

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::STOPS;

constexpr Float HUNDRED = 100.0f;

auto of(auto &ramp, Kind kind, auto &&act) {
  return kind == COLOURS ? act(ramp.stops) : act(ramp.veils);
}

template <typename Type>
auto followed(Vector<Type> &all, Whole stop, Float place) -> Whole {
  Type own = all[stop];
  own.place = std::clamp(place, 0.0f, ::HUNDRED);
  all.erase(all.begin() + Integer(stop));
  const auto after = std::ranges::upper_bound(all, own.place, {}, &Type::place);
  const auto before =
    std::ranges::lower_bound(all, own.place, {}, &Type::place);
  const auto at = std::clamp(all.begin() + Integer(stop), before, after);
  return Whole(all.insert(at, own) - all.begin());
}

}  // namespace

auto PHOTO::RECIPE::STOPS::count(const Ramp &ramp, Kind kind) -> Whole {
  return ::of(ramp, kind, [](const auto &all) -> Whole { return all.size(); });
}

auto PHOTO::RECIPE::STOPS::place(const Ramp &ramp, Kind kind, Whole stop)
  -> Float {
  return ::of(ramp, kind, [stop](const auto &all) -> Float {
    return stop < all.size() ? all[stop].place : 0.0f;
  });
}

auto PHOTO::RECIPE::STOPS::near(
  const Ramp &ramp, Kind kind, Float place, Float within) -> Whole {
  Whole best = NONE;
  for (Whole one = 0; one < count(ramp, kind); ++one)
    if (const Float away =
          std::fabs(STOPS::place(ramp, kind, one) - place);
        away <= within) {
      within = away;
      best = one;
    }
  return best;
}

auto PHOTO::RECIPE::STOPS::added(const Ramp &ramp, Kind kind, Float place)
  -> Held {
  Held made = {sorted(ramp)};
  if (count(ramp, kind) >= MOST) return made;
  place = std::clamp(place, 0.0f, ::HUNDRED);
  if (kind == COLOURS)
    made.ramp.stops.push_back({place, colour(made.ramp, place)});
  else
    made.ramp.veils.push_back({place, opacity(made.ramp, place)});
  return moved(made.ramp, kind, count(made.ramp, kind) - 1, place);
}

auto PHOTO::RECIPE::STOPS::moved(
  const Ramp &ramp, Kind kind, Whole stop, Float place) -> Held {
  Held made = {ramp, stop};
  if (stop >= count(ramp, kind)) return {ramp, NONE};
  made.stop = ::of(made.ramp, kind, [&](auto &all) {
    return ::followed(all, stop, place);
  });
  return made;
}

auto PHOTO::RECIPE::STOPS::removed(const Ramp &ramp, Kind kind, Whole stop)
  -> Held {
  const Whole all = count(ramp, kind);
  if (stop >= all || all <= LEAST) return {ramp, stop};
  Held made = {ramp, stop == 0 ? 0 : stop - 1};
  ::of(made.ramp, kind, [stop](auto &one) {
    one.erase(one.begin() + Integer(stop));
  });
  return made;
}
