// SPDX-License-Identifier: AGPL-3.0-or-later
#include "export.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole SHOWN = 141;

void opened() {
  const Whole document = VIEWS::EXPORT::standing().document;
  if (document != DOCUMENTS::GET::front())
    VIEWS::EXPORT::standing() = VIEWS::EXPORT::begun(DOCUMENTS::GET::front());
}

void turned() {
  ::opened();
  if (VIEWS::EXPORT::standing().document == 0) return RAISED::lower();
  const GUI::Handle page = RAISED::GET::page();
  VIEWS::EXPORT::choose(page);
  VIEWS::EXPORT::path(page);
  VIEWS::EXPORT::size(page);
  VIEWS::EXPORT::write(page);
}

void answered() {
  SESSION::EXPORT::turn();
  VIEWS::EXPORT::chosen();
  VIEWS::EXPORT::landed();
}

auto left(RAISED::Leaving) -> Flag {
  VIEWS::EXPORT::standing() = {};
  SESSION::EXPORT::forget();
  return true;
}

const Flag filed = RAISED::offer(
                     {.name = VIEWS::EXPORT::NAME,
                      .panel = "export.window",
                      .title = "export.title",
                      .first = "export.format",
                      .call = VIEWS::EXPORT::WRITE,
                      .seat = RAISED::CANVAS,
                      .opened = ::opened,
                      .turn = ::turned,
                      .leaving = ::left,
                      .cancel = VIEWS::EXPORT::CANCEL}) &&
                   VIEWS::offer(
                     Turn{
                       .name = VIEWS::EXPORT::NAME,
                       .stage = TURN,
                       .rank = ::SHOWN,
                       .turn = ::answered});

}  // namespace

auto PHOTO::VIEWS::EXPORT::standing() -> Standing & {
  static Standing standing;
  return standing;
}

auto PHOTO::VIEWS::EXPORT::stands() -> Flag {
  return String(RAISED::GET::standing()) == NAME;
}
