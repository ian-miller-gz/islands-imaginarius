// SPDX-License-Identifier: AGPL-3.0-or-later
#include "canvas.menus.hpp"

#include <algorithm>
#include <string_view>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot CHOSEN = "canvas.chosen", VIEWED = "canvas.viewed";
constexpr STRING::Hot TURNED = "edit.transform";

struct Twin {
  STRING::Hot menu = "", id = "";
  Whole rank = 0;
};
constexpr Twin TWINS[] = {
  {::CHOSEN, "select.all", 10},
  {::CHOSEN, "select.none", 20},
  {::CHOSEN, "select.last", 30},
  {::CHOSEN, "select.rest", 40},
  {::CHOSEN, "leads.select.modify", 110},
  {::CHOSEN, "select.outline", 120},
  {::CHOSEN, "select.save", 130},
  {::CHOSEN, "act.layer.via.copy", 210},
  {::CHOSEN, "act.layer.via.cut", 220},
  {::CHOSEN, "edit.fill", 310},
  {::CHOSEN, "edit.free", 320},
  {::VIEWED, "view.fit", 10},
  {::VIEWED, "view.fill", 20},
  {::VIEWED, "view.actual", 30},
  {::VIEWED, "view.double", 40},
  {::VIEWED, "view.in", 110},
  {::VIEWED, "view.out", 120}};

struct Under {
  STRING::Hot tool = "", menu = "";
};
constexpr Under UNDER[] = {
  {"move", CANVAS::MENUS::LAYERS},
  {"marquee", ::CHOSEN},
  {"elliptical", ::CHOSEN},
  {"lasso", ::CHOSEN},
  {"polygonal", ::CHOSEN},
  {"quick", ::CHOSEN},
  {"wand", ::CHOSEN},
  {"hand", ::VIEWED},
  {"zoom", ::VIEWED},
  {"transform", ::TURNED}};

void twinned() {
  static const Flag once = std::ranges::all_of(::TWINS, [](const Twin &twin) {
    const Vector<MENU::Row> &rows = MENU::GET::filed();
    const auto at = std::ranges::find(
      rows, std::string_view(twin.id),
      [](const MENU::Row &row) { return std::string_view(row.id); });
    if (at == rows.end()) return true;
    MENU::Row row = *at;
    row.menu = twin.menu;
    row.rank = twin.rank;
    return MENU::offer(row);
  });
  static_cast<void>(once);
}

}  // namespace

auto PHOTO::VIEWS::CANVAS::MENUS::wanted() -> STRING::Hot {
  const std::string_view tool = ROSTER::GET::lent()
                                  ? ROSTER::GET::options().name
                                  : ROSTER::GET::hand().name;
  const auto at = std::ranges::find(
    ::UNDER, tool, [](const Under &one) { return std::string_view(one.tool); });
  return at == std::end(::UNDER) ? "" : at->menu;
}

void PHOTO::VIEWS::CANVAS::MENUS::raise(
  const PRESS::Pull &pull, const RAISED::Control &at) {
  const STRING::Hot menu = wanted();
  if (std::string_view(menu) == LAYERS) return list(pull, at);
  ::twinned();
  if (*menu != '\0') MENU::raise(menu, at);
}
