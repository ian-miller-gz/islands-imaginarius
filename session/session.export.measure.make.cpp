// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "session.export.measure.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION::EXPORT;

struct Measure {
  Coding coding;
  Vector<Byte> bytes;
  THREADS::Shared<Float> done{0.0f};
};

auto turned(Measure &measure, WORK::Desk &desk) -> Flag {
  const WORK::Share share = [&desk](Whole parts, const WORK::Part &part) {
    return WORK::share(desk, parts, part);
  };
  return SESSION::EXPORT::turn(
    measure.coding, share, measure.bytes, measure.done);
}

void kept(Measure &measure, Flag whole) {
  Measuring &now = measuring();
  if (!now.asked) return;
  measure.coding.writer = {};
  measure.coding.patches = {};
  now.made = std::move(measure.coding);
  now.file = nullptr;
  if (whole)
    now.file = std::make_shared<const Vector<Byte>>(std::move(measure.bytes));
}

}  // namespace

void PHOTO::SESSION::EXPORT::begin() {
  Measuring &now = measuring();
  now.begun = true;
  if (!now.desk) now.desk = WORK::create(true);
  Hand had = hand(now.picture, now.choice);
  const auto measure = std::make_shared<Measure>();
  measure->coding = {
    .picture = now.picture,
    .choice = now.choice,
    .whole = std::move(had.whole),
    .sized = std::move(had.sized)};
  WORK::Desk &desk = *now.desk;
  WORK::ask(
    desk, {.turn = [measure, &desk] { return ::turned(*measure, desk); },
           .land = [measure] { ::kept(*measure, true); },
           .drop = [measure] { ::kept(*measure, false); }});
}
