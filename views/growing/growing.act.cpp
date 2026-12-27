// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "growing.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using GROWING::act;
using PRESS::Pull;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot HIDDEN = "note.hidden";
constexpr Float CENT = 100.0f;
Whole numbers = 0;

auto joined(const Pull &pull) -> TOOLS::SELECT::Join {
  const TOOLS::SELECT::Join join = SELECTION::join(pull);
  if (join == TOOLS::SELECT::NEW && act().document != 0)
    return TOOLS::SELECT::ADD;
  if (join != TOOLS::SELECT::INTERSECT) return join;
  return pull.alt ? TOOLS::SELECT::SUBTRACT : TOOLS::SELECT::NEW;
}

}  // namespace

auto PHOTO::VIEWS::GROWING::act() -> Act & {
  static Act one;
  return one;
}

auto PHOTO::VIEWS::GROWING::next() -> Act & {
  static Act one;
  return one;
}

auto PHOTO::VIEWS::GROWING::held() -> Act & {
  return next().document != 0 ? next() : act();
}

void PHOTO::VIEWS::GROWING::begin(const Pull &pull) {
  if (next().document != 0) return;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(pull.document);
  const Flag all = OWN::value(NAME, "all") > 0.0f;
  if (!all && PICTURE::barred(picture, picture.aimed).hidden)
    return FOOT::note(FOOT::TOLD, ::HIDDEN);
  Act made{
    .document = pull.document,
    .join = ::joined(pull),
    .shown = all,
    .number = ++::numbers};
  made.stroke = {
    .size = OWN::value(NAME, "size"),
    .firm = OWN::value(NAME, "hardness") / ::CENT,
    .taken = made.join == SELECT::SUBTRACT};
  (act().document != 0 ? next() : act()) = std::move(made);
}

void PHOTO::VIEWS::GROWING::reach(VIEWPORT::Point at) {
  Vector<PICTURE::Spot> &spots = held().stroke.spots;
  const PICTURE::Spot to{double(at.x), double(at.y)};
  if (spots.empty() || !(spots.back() == to)) spots.push_back(to);
}

auto PHOTO::VIEWS::GROWING::drop() -> Flag {
  const Act last = std::exchange(act(), std::exchange(next(), {}));
  if (last.document == 0) return false;
  ANTS::hide(last.document, ANTS::HAND);
  if (last.works) static_cast<void>(WORK::ACTS::halt(last.document));
  return true;
}
