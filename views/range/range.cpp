// SPDX-License-Identifier: AGPL-3.0-or-later
#include "range.hpp"

#include <utility>

#include "../../session.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RANGE::trial;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot MENU = "select";
constexpr Whole RANK = 120;
constexpr Float DEEP = 160, MOST = 200, RESTING = 40;

Whole numbers = 0;

void asked(const SHEET::Values &values) {
  const SHEET::Sheet &sheet = RANGE::sheet();
  RANGE::Trial &now = trial();
  now.view = RANGE::View(Whole(SHEET::told(sheet, values, "view")));
  now.asked.fuzziness = SHEET::told(sheet, values, "fuzziness");
  now.asked.invert = SHEET::told(sheet, values, "invert") > 0.0f;
}

const Flag filed = FORM::offer(
  FORM::Form{
    .sheet = RANGE::sheet(),
    .use = FORM::EDIT,
    .menu = ::MENU,
    .rank = ::RANK,
    .open = RANGE::begin,
    .tried = RANGE::show,
    .rest = RANGE::rest,
    .land = RANGE::land,
    .drop = [] { static_cast<void>(RANGE::drop()); },
    .picks = true});

}  // namespace

auto PHOTO::VIEWS::RANGE::sheet() -> const SHEET::Sheet & {
  static const SHEET::Sheet sheet{
    .name = NAME,
    .title = TITLE,
    .fields = {
      {.id = "mask", .kind = SHEET::BOARD, .deep = ::DEEP},
      {.id = "view", .kind = SHEET::CHOICE, .words = {"lines", "mask", "film"}},
      {.id = "fuzziness", .most = ::MOST, .resting = ::RESTING},
      {.id = "invert", .kind = SHEET::TICK}}};
  return sheet;
}

auto PHOTO::VIEWS::RANGE::trial() -> Trial & {
  static Trial one;
  return one;
}

auto PHOTO::VIEWS::RANGE::begin() -> Flag {
  static_cast<void>(drop());
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return false;
  trial() = {
    .document = front,
    .asked =
      {.samples = LIKE::joined({}, SESSION::COLOURS::GET::first(), false, 0)},
    .before = LENS::GET::sight(front),
    .number = ++::numbers};
  return true;
}

void PHOTO::VIEWS::RANGE::show(const SHEET::Values &values) {
  if (!trial().chosen) RAISED::title("range.ask");
  ::asked(values);
  trial().shows = true;
}

void PHOTO::VIEWS::RANGE::rest() { trial().shows = false; }

void PHOTO::VIEWS::RANGE::land(const SHEET::Values &values) {
  ::asked(values);
  trial().lands = true;
}

auto PHOTO::VIEWS::RANGE::drop() -> Flag {
  const Trial last = std::exchange(trial(), {});
  if (last.document == 0) return false;
  ANTS::hide(last.document, ANTS::HAND);
  if (DOCUMENTS::GET::stands(last.document))
    LENS::show(last.document, last.before);
  if (last.works) static_cast<void>(WORK::ACTS::halt(last.document));
  return true;
}
