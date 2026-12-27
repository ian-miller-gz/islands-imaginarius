// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <string_view>

#include "../../work.hpp"
#include "type.fonts.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TYPING::act;
namespace LETTERS = RECIPE::LETTERS;

WORK::Desk desk{true};

void settled(const FONTS::Face &face) {
  const String now = TYPING::word(*TYPING::next(), LETTERS::PLACE);
  if (!TYPING::faced() && now != FONTS::written(face))
    TYPING::next() = LETTERS::faced(TYPING::next(), face);
}

void landed(const std::shared_ptr<FONTS::Book> &book) {
  FONTS::publish(book);
  if (TYPING::faced()) return;
  const FONTS::Face face = FONTS::first(*book);
  const String before = TYPING::word(*TYPING::next(), LETTERS::PLACE);
  TYPING::next() = LETTERS::faced(TYPING::next(), face);
  if (act().document == 0 || act().layer != 0) return;
  if (TYPING::word(*act().rule, LETTERS::PLACE) != before) return;
  act().rule = LETTERS::faced(act().rule, face);
  TYPING::refresh();
}

const Flag filed = VIEWS::offer(
  Turn{.name = "type.walk", .stage = HEAD, .turn = [] { WORK::turn(::desk); }});

}  // namespace

void PHOTO::VIEWS::TYPING::seek() {
  if (FONTS::book()->whole) return ::settled(FONTS::first(*FONTS::book()));
  if (WORK::GET::busy(::desk)) return;
  const auto made = std::make_shared<FONTS::Book>();
  WORK::ask(
    ::desk, {.turn =
               [made, folders = FONTS::folders()] {
                 *made =
                   FONTS::walked(folders, [] { return ::desk.halted.load(); });
                 return true;
               },
             .land = [made] { ::landed(made); },
             .drop = [] {}});
}

void PHOTO::VIEWS::TYPING::close() {
  forget();
  LIST::close();
  WORK::close(::desk);
}
