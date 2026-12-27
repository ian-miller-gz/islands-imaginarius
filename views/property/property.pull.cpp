// SPDX-License-Identifier: AGPL-3.0-or-later
#include "property.pull.hpp"

#include <algorithm>
#include <utility>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PROPERTY::hand;
using PROPERTY::Pull;
namespace DOCUMENTS = SESSION::DOCUMENTS;

auto aims(const PICTURE::Picture &picture) -> Pull {
  return {
    .document = DOCUMENTS::GET::front(),
    .layer = picture.aimed,
    .face = picture.face,
    .held = PROPERTY::stands().held};
}

auto same(const Pull &one, const Pull &other) -> Flag {
  return one.document == other.document && one.layer == other.layer &&
         one.face == other.face && one.held == other.held;
}

void followed(const Pull &now) {
  if (hand().held != nullptr && !::same(hand(), now)) PROPERTY::drop();
  if (hand().trying && !PROPERTY::ours())
    hand() = {.deaf = true, .typed = hand().typed};
}

void begun(const Pull &now, const SHEET::Sheet &sheet) {
  static Pull last;
  if (::same(last, now)) return;
  last = now;
  PROPERTY::standing().page = SHEET::opening(sheet);
}

}  // namespace

void PHOTO::VIEWS::PROPERTY::drop() {
  if (hand().trying && ours()) static_cast<void>(TRIAL::drop());
  hand() = {};
}

auto PHOTO::VIEWS::PROPERTY::values() -> const SHEET::Values & {
  return standing().values;
}

auto PHOTO::VIEWS::PROPERTY::locked(const PICTURE::Picture &picture) -> Flag {
  if (!PICTURE::layer(picture, picture.aimed).facts.locked) return false;
  FOOT::note(FOOT::TOLD, "note.locked");
  return true;
}

void PHOTO::VIEWS::PROPERTY::land(SHEET::Values values) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0 || stands().held == nullptr) return;
  standing().values = std::move(values);
  heard(VALUES::SET, ::aims(seen()));
  step();
}

void PHOTO::VIEWS::PROPERTY::pull(GUI::Handle page) {
  const Case *held = stands().held;
  const SHEET::Sheet *sheet = stands().sheet;
  if (held == nullptr || sheet == nullptr) return drop();
  const Whole front = DOCUMENTS::GET::front();
  const PICTURE::Picture &picture = seen();
  const Pull now = ::aims(picture);
  ::followed(now);
  if (!hand().stands) standing().values = held->got(picture);
  ::begun(now, *sheet);
  hear(page, *sheet, now);
  const Whole acted = standing().acted;
  VALUES::loosen(NAME, *sheet);
  step();
  if (acted != NONE && held->act != nullptr)
    held->act(front, sheet->fields[acted].id);
}
