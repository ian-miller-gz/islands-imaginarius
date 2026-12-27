// SPDX-License-Identifier: AGPL-3.0-or-later
#include "histogram.hpp"

#include "../../text.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Whole RANK = 125;

struct Made {
  Float wide = 0.0f;
  Whole told = NONE, turn = NONE;
  auto operator==(const Made &) const -> Flag = default;
};
Made made;

auto standing() -> VALUES::Standing & {
  static VALUES::Standing one{.values = SHEET::rest(HISTOGRAM::sheet())};
  return one;
}

void renewed() {
  const Made one{
    ROOM::GET::plan().column.w, PHOTO::TEXT::GET::generation(),
    FACE::GET::turns()};
  if (one == ::made) return;
  ::made = one;
  const String page = HISTOGRAM::page(one.wide);
  FACE::give(HISTOGRAM::NAME, {page.begin(), page.end()});
}

void turned() {
  if (!DOCK::GET::shown(HISTOGRAM::NAME)) return;
  ::renewed();
  const GUI::Handle page = FACE::GET::page(HISTOGRAM::NAME);
  if (page == GUI::NONE) return;
  static_cast<void>(
    VALUES::turn(HISTOGRAM::NAME, HISTOGRAM::sheet(), ::standing()));
  HISTOGRAM::facts(page, HISTOGRAM::View(Whole(::standing().values.front())));
}

void under(GFX::Pass &pass) {
  VALUES::lay(
    pass, HISTOGRAM::NAME, HISTOGRAM::sheet(), ::standing(),
    DOCK::GET::seat(HISTOGRAM::NAME));
}

const Flag filed = VIEWS::offer(
                     Turn{
                       .name = HISTOGRAM::NAME,
                       .stage = TURN,
                       .rank = ::RANK,
                       .turn = ::turned}) &&
                   FACE::offer(
                     FACE::Page{
                       .name = HISTOGRAM::NAME,
                       .layout = HISTOGRAM::NAME,
                       .rank = FACE::PANEL,
                       .under = ::under,
                       .panel = "tones.panel",
                       .seat = DOCK::GET::seat}) &&
                   DOCK::offer(
                     DOCK::Panel{
                       .name = HISTOGRAM::NAME,
                       .page = HISTOGRAM::NAME,
                       .title = "dock.histogram",
                       .group = DOCK::COLOUR,
                       .rank = 2,
                       .wanted = HISTOGRAM::deep,
                       .body = "tones.body"});

}  // namespace
