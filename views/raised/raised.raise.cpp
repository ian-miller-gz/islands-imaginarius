// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../../text.hpp"
#include "raised.internal.hpp"
#include "raised.menu.hpp"

namespace {
using namespace PHOTO::VIEWS;
using RAISED::Level;
using RAISED::Standing;
using RAISED::Window;

auto level(const Window &row) -> Level {
  return row.holds ? RAISED::UNDER : RAISED::OVER;
}

auto raised(const Window &row, const RAISED::Control &at) -> Flag {
  const Standing &now = RAISED::state(::level(row));
  const RAISED::Control &by = now.hung.at.control;
  return std::string_view(now.name) == row.name &&
         std::string_view(by.page) == at.page &&
         std::string_view(by.id) == at.id;
}

auto cleared(const Window &row, const RAISED::Control &at) -> Flag {
  const std::string_view held = RAISED::state(RAISED::UNDER).name;
  const Flag stays = !row.holds && !held.empty() && held == at.page;
  return RAISED::leave(RAISED::OVER, RAISED::REPLACED) &&
         (stays || RAISED::leave(RAISED::UNDER, RAISED::REPLACED));
}

}  // namespace

void PHOTO::VIEWS::RAISED::raise(STRING::Hot name, const Control &at) {
  const Window *row = find(name);
  if (row == nullptr) return;
  if (::raised(*row, at)) {
    static_cast<void>(leave(::level(*row), BUTTON));
    return;
  }
  if (!::cleared(*row, at)) return;
  MENU::lower();
  close();
  Standing &now = state(::level(*row));
  hang(now.hung, at, row->seat);
  now.name = row->name;
  now.pulled = false;
  title(row->title);
  settle();
  if (row->opened == nullptr) return;
  row->opened();
  settle();
}

void PHOTO::VIEWS::RAISED::title(STRING::Hot id) {
  state(top()).title = PHOTO::TEXT::get(id);
}
