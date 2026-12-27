// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <sstream>
#include <string_view>

#include "sheet.page.hpp"

namespace {
constexpr std::string_view PANEL = "panel ", PLACE = " x=0 y=0 ";
}  // namespace

auto PHOTO::SHEET::nested(const String &page, Float x, Float y, Whole deep)
  -> String {
  std::istringstream lines(page);
  const String margin(deep, ' ');
  String made;
  Whole panels = 0;
  for (String line; std::getline(lines, line);) {
    if (line.starts_with(::PANEL) && ++panels == 1)
      if (const Whole at = line.find(::PLACE); at != String::npos)
        line.replace(at, ::PLACE.size(), std::format(" x={:g} y={:g} ", x, y));
    if (panels == 1 && !line.empty()) made += margin + line + "\n";
  }
  return made;
}
