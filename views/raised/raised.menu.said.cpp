// SPDX-License-Identifier: AGPL-3.0-or-later
#include "raised.menu.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS::MENU;

auto said(const Line &line, Flag lit) -> String {
  String text = line.begins ? "\n  -" : "";
  text += lit ? "\n  > " : "\n    ";
  if (line.ticked) text += "* ";
  text += line.text;
  if (*line.leads != '\0') text += String(" ... ") + line.leads;
  if (!line.key.empty()) text += " [" + line.key + "]";
  return line.able ? text : text + " (idle)";
}

}  // namespace

auto PHOTO::VIEWS::MENU::GET::said() -> String {
  String text;
  for (const Level level : {FIRST, SECOND}) {
    if (!stands(level)) continue;
    const Standing &now = state(level);
    text += (text.empty() ? "" : "\n") + String(now.name) + ":";
    for (Whole row = 0; row < now.lines.size(); ++row)
      text += ::said(now.lines[row], now.lit && row == now.cursor);
  }
  return text.empty() ? "no menu" : text;
}
