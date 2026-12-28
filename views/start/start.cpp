// SPDX-License-Identifier: AGPL-3.0-or-later
#include "start.hpp"

#include <algorithm>
#include <format>
#include <utility>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace RECENT = SESSION::RECENT;

constexpr Whole LAST = 920;

Whole asked = NONE;

auto bare() -> Flag { return SESSION::DOCUMENTS::GET::all().empty(); }

auto planned() -> START::Plan {
  if (!::bare()) return {};
  const Flag upper = SPLIT::GET::body(SPLIT::UPPER).w > 0.0f;
  const GFX::Viewport body =
    SPLIT::GET::body(upper ? SPLIT::UPPER : SPLIT::LOWER);
  return START::plan(ROOM::boxed(body), START::files().size());
}

auto placed() -> GFX::Viewport { return ROOM::placed(::planned().sheet); }

void acted(std::string_view id) {
  const Vector<MENU::Row> &rows = MENU::GET::filed();
  const auto row = std::ranges::find_if(
    rows, [id](const MENU::Row &one) { return id == one.id; });
  if (row != rows.end() && row->act != nullptr) row->act();
}

void looked() {
  const Whole count = RECENT::GET::paths().size();
  if (!::bare()) return static_cast<void>(::asked = NONE);
  if (std::exchange(::asked, count) != count) RECENT::look();
}

void turned() {
  ::looked();
  const START::Plan plan = ::planned();
  if (plan.sheet.w <= 0.0f) return;
  const GUI::Handle page = FACE::GET::page(START::PAGE);
  if (FACE::GET::over() == page) START::press(page);
  START::lay(page, plan);
}

const Flag filed =
  FACE::offer(
    FACE::Page{
      .name = START::PAGE,
      .layout = START::PAGE,
      .rank = FACE::START,
      .place = ::placed,
      .panel = "start.sheet"}) &&
  VIEWS::offer(
    Turn{.name = START::PAGE, .stage = TURN, .rank = ::LAST, .turn = ::turned});

}  // namespace

void PHOTO::VIEWS::START::press(GUI::Handle page) {
  if (GUI::GET::clicked(page, "start.open")) return ::acted("file.open");
  if (GUI::GET::clicked(page, "start.new"))
    return RAISED::raise("new", {PAGE, "start.new"});
  if (GUI::GET::clicked(page, "start.sample")) return sample();
  const Vector<RECENT::Fact> all = files();
  for (Whole row = 0; row < all.size(); ++row)
    if (GUI::GET::clicked(page, std::format("start.{}", row).c_str()))
      return SESSION::FILING::open(all[row].path);
}

auto PHOTO::VIEWS::START::files() -> Vector<RECENT::Fact> {
  Vector<RECENT::Fact> files;
  const Vector<String> &paths = RECENT::GET::paths();
  for (const RECENT::Fact &one : RECENT::GET::facts())
    if (files.size() < ROWS && std::ranges::contains(paths, one.path))
      files.push_back(one);
  return files;
}

auto PHOTO::VIEWS::START::GET::stands() -> Flag {
  return ::planned().sheet.w > 0.0f;
}

auto PHOTO::VIEWS::START::GET::rows() -> Vector<String> {
  Vector<String> rows;
  for (const RECENT::Fact &one : files()) rows.push_back(one.path);
  rows.resize(std::min(rows.size(), ::planned().rows));
  return rows;
}
