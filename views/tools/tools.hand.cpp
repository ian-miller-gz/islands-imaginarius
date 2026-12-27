// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "tools.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using ROSTER::Tool;

String worn;
PANEL::Born born;

auto handed(const Tool &tool) -> Flag {
  return std::string_view(tool.name) == ROSTER::GET::hand().name;
}

void dressed(GUI::Handle page) {
  for (const Tool &tool : ROSTER::GET::tools()) {
    if (*tool.page != '\0' && !::handed(tool))
      GUI::set(page, tool.page, GUI::Visibility{false});
  }
  const STRING::Hot options = ROSTER::GET::hand().page;
  if (*options != '\0') GUI::set(page, options, GUI::Visibility{true});
}

}  // namespace

void PHOTO::VIEWS::PANEL::hold(GUI::Handle page) {
  const STRING::Hot hand = ROSTER::GET::hand().name;
  const Flag fresh = anew(page, ::born);
  if (!fresh && ::worn == hand) return;
  ::worn = hand;
  RAISED::rest(PAGE, PLATE);
  ::dressed(page);
}

auto PHOTO::VIEWS::PANEL::GET::options() -> Float {
  const STRING::Hot options = ROSTER::GET::hand().page;
  if (*options == '\0') return 0.0f;
  return GUI::GET::extent(FACE::GET::page(PAGE), options).h;
}
