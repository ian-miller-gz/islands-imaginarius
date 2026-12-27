// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <utility>

#include "../../session.hpp"
#include "stroke.ends.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using STROKE::act;
using TOOLS::STROKE::Place;
using VIEWPORT::Point;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Float SQUARE = 4.0f;
constexpr Float NEAR = 0.25f;

void reached(STROKE::Act &now, const Place &place) {
  const Flag near =
    now.begun &&
    std::hypot(place.x - now.last.x, place.y - now.last.y) < ::NEAR;
  if (near) return;
  now.begun = true;
  now.last = place;
  now.engine.reach(place);
}

void told(const DOCUMENTS::Told &told) {
  if (told.edit.kind != PICTURE::FRAMED) return;
  STROKE::ends().erase(told.document);
  STROKE::Act &now = act();
  if (told.document != now.document) return;
  const Float sign = told.way == DOCUMENTS::UNDONE ? 1.0f : -1.0f;
  const auto moved = [&](Point &at) {
    at.x += sign * Float(told.edit.corner.x);
    at.y += sign * Float(told.edit.corner.y);
  };
  for (STROKE::Sample &one : now.samples) moved(one.at);
  moved(now.hold.from);
  moved(now.at);
}

void closed(Whole document) {
  STROKE::ends().erase(document);
  if (document == act().document) static_cast<void>(STROKE::drop());
}

const Flag filed = DOCUMENTS::offer(
  {.name = "stroke", .told = ::told, .closed = ::closed});

}  // namespace

auto PHOTO::VIEWS::STROKE::ends() -> Map<Whole, Point> & {
  static Map<Whole, Point> places;
  return places;
}

void PHOTO::VIEWS::STROKE::walk(Act &now) {
  const Float smoothing = OWN::value(now.way.tool, "smoothing");
  const Float square =
    ::SQUARE / VIEWPORTS::GET::standing(now.region).scale;
  for (const Sample &one : std::exchange(now.samples, {})) {
    if (one.shift && !std::exchange(now.straight, one.shift))
      now.hold = {.from = now.at};
    now.straight = one.shift;
    now.at = one.shift ? held(now.hold, one.at, square) : one.at;
    const Place hand{now.at.x, now.at.y};
    ::reached(now, follow(now.hand, hand, smoothing, one.seconds));
  }
  if (now.released) ::reached(now, {now.at.x, now.at.y});
}
