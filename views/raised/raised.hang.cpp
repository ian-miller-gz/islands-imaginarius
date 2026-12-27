// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "raised.canvas.hpp"
#include "raised.internal.hpp"

namespace {
using namespace PHOTO::VIEWS;
using ROOM::Box;

auto document(const RAISED::Control &control) -> Box {
  for (const FACE::Page &page : FACE::GET::pages())
    if (std::string_view(page.name) == control.page && *page.panel != '\0')
      return RAISED::box({control.page, page.panel});
  return RAISED::box(control);
}

auto spaced() -> Box {
  const Box whole = RAISED::room();
  const Float wide = std::max(whole.w - 2 * ROOM::AIR, 0.0f);
  return {whole.x + ROOM::AIR, whole.y, wide, whole.h};
}

auto based(const RAISED::Control &control, RAISED::Seat seat) -> Box {
  const Box at = RAISED::box(control);
  if (seat != RAISED::COLUMN && seat != RAISED::ASIDE) return at;
  const Box whole = ::document(control);
  if (seat == RAISED::COLUMN) return whole;
  if (at.h <= 0.0f) return at;
  return {whole.x, at.y, whole.w, at.h};
}

auto sided(const RAISED::Hung &hung) -> RAISED::Seat {
  const Box at = RAISED::box(hung.at.control);
  const Flag bar = ::document(hung.at.control).h < 2 * at.h;
  return hung.seat == RAISED::ASIDE && bar ? RAISED::BESIDE : hung.seat;
}

auto cleared(const String &page) -> Float {
  const Box options = ROOM::GET::plan().options;
  const Flag over = page == "photo" || page == "options";
  return over ? options.y + options.h + ROOM::AIR : 0.0f;
}

}  // namespace

void PHOTO::VIEWS::RAISED::hang(Hung &hung, const Control &at, Seat seat) {
  hung.at.page = at.page;
  hung.at.id = at.id;
  hung.at.control = {hung.at.page.c_str(), hung.at.id.c_str()};
  hung.seat = seat;
  hung.box = {};
  hung.north = ::cleared(hung.at.page);
  hung.born = GUI::GET::polls();
}

void PHOTO::VIEWS::RAISED::hang(Hung &hung, Float wide, Float deep) {
  if (hung.seat == CANVAS) return void(hung.box = spread(wide, deep));
  const Seat side = ::sided(hung);
  const Box at = ::based(hung.at.control, side);
  const Flag stands = at.w > 0.0f && at.h > 0.0f;
  if (stands || hung.box.w <= 0.0f)
    hung.box = seat(at, wide, deep, ::spaced(), stands ? side : CENTRE);
  else
    hung.box = within({hung.box.x, hung.box.y, wide, deep}, room());
  const Float last = room().y + room().h - deep;
  hung.box.y = std::max(hung.box.y, std::min(hung.north, last));
}

auto PHOTO::VIEWS::RAISED::outside(const Hung &hung, const Press &press)
  -> Flag {
  return press.stands && hung.born != GUI::GET::polls() &&
         !holds(hung.box, press.at) && !holds(box(hung.at.control), press.at);
}

auto PHOTO::VIEWS::RAISED::box(const Control &control) -> Box {
  const GUI::Handle page = FACE::GET::page(control.page);
  if (page == GUI::NONE || *control.id == '\0') return {};
  if (!GUI::GET::visibility(page, control.id)) return {};
  const auto at = GUI::GET::origin(page, control.id);
  const auto size = GUI::GET::measured(page, control.id);
  return {at.x, at.y, size.w, size.h};
}

auto PHOTO::VIEWS::RAISED::holds(const Box &box, GUI::Position at) -> Flag {
  return at.x >= box.x && at.x < box.x + box.w && at.y >= box.y &&
         at.y < box.y + box.h;
}
