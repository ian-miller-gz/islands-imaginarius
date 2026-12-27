// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../session.hpp"
#include "../text.hpp"
#include "raised/raised.menu.hpp"
#include "split/split.asked.hpp"
#include "views.frame.hpp"
#include "views.leaving.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot MENU_OF = "tab.menu";
enum Row { CLOSE, OTHERS, ALL };

Whole asked = 0;

void raised(Whole region, Whole document) {
  const SPLIT::Cross tab = SPLIT::GET::tab(region, document);
  if (tab.id.empty()) return;
  ::asked = document;
  const Flag others = DOCUMENTS::GET::all().size() > 1;
  MENU::raise(
    ::MENU_OF,
    {{.text = PHOTO::TEXT::get("tab.close")},
     {.text = PHOTO::TEXT::get("tab.others"), .able = others},
     {.text = PHOTO::TEXT::get("tab.all")}},
    {tab.page, tab.id.c_str()});
}

void turned() {
  const Whole row = MENU::taken(::MENU_OF);
  if (row == NONE) return;
  if (row == ::CLOSE) return LEAVING::close(::asked);
  Vector<Whole> all = DOCUMENTS::GET::all();
  if (row == ::OTHERS) std::erase(all, ::asked);
  LEAVING::close(all);
}

const Flag filed = [] {
  SPLIT::asked(::raised);
  return VIEWS::offer(Turn{.name = "tabs", .stage = TURN, .turn = ::turned});
}();

}  // namespace
