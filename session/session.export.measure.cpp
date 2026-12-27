// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.export.measure.hpp"

#include "session.documents.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION;
using namespace PHOTO::SESSION::EXPORT;
using Clock = std::chrono::steady_clock;

constexpr std::chrono::milliseconds QUIET{150};

}  // namespace

auto PHOTO::SESSION::EXPORT::measuring() -> Measuring & {
  static Measuring held;
  return held;
}

void PHOTO::SESSION::EXPORT::measure(Whole document, const Choice &choice) {
  Measuring &now = measuring();
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (
    !now.asked || now.choice != choice ||
    !alike(now.picture, picture, choice)) {
    still();
    now.asked = true;
    now.picture = picture;
    now.choice = choice;
    now.since = Clock::now();
  }
  if (now.begun || Clock::now() - now.since < ::QUIET) return;
  if (GET::measured(document, choice)) return;
  if (GET::fits(GET::sides(document, choice), choice)) begin();
}

void PHOTO::SESSION::EXPORT::still() {
  Measuring &now = measuring();
  now.begun = false;
  if (now.desk) static_cast<void>(WORK::halt(*now.desk));
}

void PHOTO::SESSION::EXPORT::forget() {
  still();
  Measuring &now = measuring();
  now.asked = false;
  now.picture = {};
  now.made = {};
  now.file = nullptr;
}

auto PHOTO::SESSION::EXPORT::hand(
  const PICTURE::Picture &picture, const Choice &choice) -> Hand {
  const auto &[desk, asked, begun, wanted, chosen, since, made, file] =
    measuring();
  if (!alike(made.picture, picture, choice)) return {};
  Hand hand;
  if (made.whole) hand.whole = std::make_shared<Plate>(*made.whole);
  if (made.sized && made.choice.percent == choice.percent)
    hand.sized = std::make_shared<Plate>(*made.sized);
  if (made.choice == choice) hand.file = file;
  return hand;
}

void PHOTO::SESSION::EXPORT::turn() {
  if (measuring().desk) WORK::turn(*measuring().desk);
}

void PHOTO::SESSION::EXPORT::close() {
  forget();
  if (measuring().desk) WORK::close(*measuring().desk);
  measuring().desk = nullptr;
}

auto PHOTO::SESSION::EXPORT::GET::measured(Whole document, const Choice &choice)
  -> std::optional<Whole> {
  const Hand had = hand(DOCUMENTS::GET::picture(document), choice);
  if (!had.file) return {};
  return had.file->size();
}

auto PHOTO::SESSION::EXPORT::GET::wanted() -> const Choice & {
  return measuring().choice;
}
