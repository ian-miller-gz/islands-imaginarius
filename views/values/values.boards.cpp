// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "../views.face.stray.hpp"
#include "values.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VALUES::Board;

STRING::Hot laid = "";
GFX::Viewport shown;

auto filed() -> Vector<Board> & {
  static Vector<Board> rows;
  return rows;
}

auto found(std::string_view name) -> const Board * {
  const auto at = std::ranges::find(::filed(), name, [](const Board &one) {
    return std::string_view(one.name);
  });
  return at == ::filed().end() ? nullptr : &*at;
}

}  // namespace

auto PHOTO::VIEWS::VALUES::offer(const Board &board) -> Flag {
  ::filed().push_back(board);
  return true;
}

auto PHOTO::VIEWS::VALUES::GET::board(const SHEET::Sheet &sheet, Whole field)
  -> const Board * {
  const SHEET::Field &one = sheet.fields[field];
  return ::found(String(sheet.name) + "." + one.id);
}

auto PHOTO::VIEWS::VALUES::boarded(const Row &row) -> Told {
  const Board *board = GET::board(row.sheet, row.field);
  if (board == nullptr || board->turn == nullptr) return STILL;
  return board->turn(row.page, row.id, row.standing);
}

auto PHOTO::VIEWS::VALUES::acted(const Row &row) -> Told {
  if (pressed(row, row.id)) row.standing.acted = row.field;
  return STILL;
}

auto PHOTO::VIEWS::VALUES::ticked(const Row &row) -> Told {
  Float &now = value(row);
  const Flag before = now > 0.5f;
  const Flag then = CELLS::ticked(row.document, row.id, before);
  now = then ? 1.0f : 0.0f;
  CELLS::tick(row.document, row.id, then);
  return then == before ? STILL : SET;
}

void PHOTO::VIEWS::VALUES::lay(
  GFX::Pass &pass, STRING::Hot page, const SHEET::Sheet &sheet,
  const Standing &standing, const GFX::Viewport &room) {
  Standing now = standing;
  const GUI::Handle document = FACE::GET::page(page);
  const auto stray = FACE::GET::stray(page);
  ::laid = page;
  ::shown = room;
  for (Whole one = 0; one < sheet.fields.size(); ++one) {
    const Board *board = GET::board(sheet, one);
    const Flag ramp = sheet.fields[one].kind == SHEET::RAMP;
    if (!ramp && (board == nullptr || board->lay == nullptr)) continue;
    const STRING::Hot id =
      kept(String(sheet.name) + "." + sheet.fields[one].id);
    const auto [x, y] = GUI::GET::origin(document, id);
    const auto [w, h] = GUI::GET::measured(document, id);
    const GFX::Viewport place = ROOM::placed({x + stray.x, y + stray.y, w, h});
    ramp ? strip({page, document, sheet, one, id, now}, place, pass)
         : board->lay(pass, place, standing);
  }
  ::laid = "";
}

auto PHOTO::VIEWS::VALUES::GET::laying() -> STRING::Hot { return ::laid; }

auto PHOTO::VIEWS::VALUES::GET::seen(const GFX::Viewport &place)
  -> GFX::Viewport {
  const auto &[x, y, w, h] = ::shown;
  if (w <= 0.0f || h <= 0.0f) return place;
  const Float west = std::max(place.x, x), north = std::max(place.y, y);
  return {
    west, north, std::max(std::min(place.x + place.w, x + w) - west, 0.0f),
    std::max(std::min(place.y + place.h, y + h) - north, 0.0f)};
}
