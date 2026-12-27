// SPDX-License-Identifier: AGPL-3.0-or-later
#include "adjust.hpp"

#include <format>

#include "../../session.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot LAYOUT = "adjust";
constexpr Whole RANK = 31;

struct Made {
  String page;
  Whole turn = NONE;
};
Made made;

void renew(Float wide) {
  const String page = TILES::page(wide);
  const Whole turn = FACE::GET::turns();
  if (page == ::made.page && turn == ::made.turn) return;
  ::made = {page, turn};
  FACE::give(TILES::NAME, {page.begin(), page.end()});
}

void turned() {
  if (!DOCK::GET::shown(TILES::NAME)) return;
  const Float wide = ROOM::GET::plan().column.w;
  ::renew(wide);
  const GUI::Handle page = FACE::GET::page(TILES::NAME);
  const Whole front = DOCUMENTS::GET::front();
  const Flag ready = front != 0 && PIECE::GET::idle(front);
  const Vector<const RECIPE::Row *> rows = ADJUST::listed();
  TILES::write(page, wide);
  for (Whole at = 0; at < rows.size(); ++at) {
    const String id = std::format("adjust.{}", at);
    const STRING::Hot ink = front != 0 ? "layer.on" : "layer.off";
    GUI::set(page, id.c_str(), GUI::Style{front != 0 ? "entry" : "idle"});
    GUI::set(page, (id + ".mark").c_str(), GUI::Style{ink});
    GUI::set(page, (id + ".name").c_str(), GUI::Style{ink});
    if (ready && GUI::GET::clicked(page, id.c_str()))
      LAYERS::adjust(front, rows[at]->sheet.name);
  }
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = TILES::NAME,
      .stage = TURN,
      .rank = ::RANK,
      .turn = ::turned}) &&
  FACE::offer(
    FACE::Page{
      .name = TILES::NAME,
      .layout = ::LAYOUT,
      .rank = FACE::PANEL,
      .panel = "adjustments.panel",
      .seat = DOCK::GET::seat}) &&
  DOCK::offer(
    DOCK::Panel{
      .name = TILES::NAME,
      .page = TILES::NAME,
      .title = "dock.adjustments",
      .group = DOCK::PROPERTIES,
      .rank = 1,
      .wanted = TILES::deep,
      .body = "adjustments.body"});

}  // namespace
