// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>

#include "../../session.hpp"
#include "polygon.hpp"
#include "polygon.sides.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Spot;
using POLYGON::Act;
using POLYGON::act;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace SELECT = POLYGON::SELECT;

constexpr Whole DRAWN = 105;

void followed(Act &now) {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  if (hover.document != now.document || !hover.over) return;
  const Spot at{double(hover.at.x), double(hover.at.y)};
  const Flag caught = POLYGON::closes(hover.region, at);
  now.hand = caught ? now.corners.front() : POLYGON::crossing(at);
  if (!caught && INPUT::GET::chord().shift)
    now.hand = POLYGON::straight(now.corners.back(), now.hand);
}

void outlined(const Act &now) {
  static Vector<Spot> last;
  static Whole of = 0;
  if (now.join == SELECT::NEW) SELECTION::cover(now.document);
  Vector<Spot> corners = now.corners;
  corners.push_back(now.closed ? corners.front() : now.hand);
  if (
    last == corners && of == now.document &&
    ANTS::GET::shown(now.document, ANTS::HAND))
    return;
  const PICTURE::Size size = DOCUMENTS::GET::picture(now.document).size;
  ANTS::show(
    now.document, ANTS::HAND,
    std::make_shared<const PICTURE::Cover>(
      PICTURE::cover(POLYGON::sides(corners, size))));
  last = std::move(corners);
  of = now.document;
}

void landed(Act &now) {
  if (now.work || !SELECTION::vacant(now.document)) return;
  if (!now.made) POLYGON::make(now);
  if (!now.made) return;
  static_cast<void>(SELECTION::take(now.document, *now.made, now.join));
  static_cast<void>(POLYGON::drop());
}

void turned() {
  Act &now = act();
  if (now.document == 0) return;
  if (now.document != DOCUMENTS::GET::front())
    return static_cast<void>(POLYGON::drop());
  if (!now.closed) ::followed(now);
  ::outlined(now);
  if (now.closed) ::landed(now);
}

void told(const DOCUMENTS::Told &told) {
  if (told.edit.kind == PICTURE::FRAMED && told.document == act().document)
    static_cast<void>(POLYGON::drop());
}

void closed(Whole document) {
  if (document == act().document) static_cast<void>(POLYGON::drop());
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = POLYGON::NAME,
      .stage = TURN,
      .rank = ::DRAWN,
      .turn = ::turned}) &&
  DOCUMENTS::offer(
    {.name = POLYGON::NAME, .told = ::told, .closed = ::closed});

}  // namespace
