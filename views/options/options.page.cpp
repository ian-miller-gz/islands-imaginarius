// SPDX-License-Identifier: AGPL-3.0-or-later
#include "options.page.hpp"

#include <format>
#include <sstream>
#include <string_view>

namespace {
using namespace PHOTO;

constexpr STRING::Hot HEAD =
  "style=styles.gui\n\n"
  "panel {} style=clear x=0 y=0 w=64 h=32\n"
  "  image options.mark style=ink frame={}:0,0 x=10 y=8 w=16 h=16\n";
constexpr STRING::Hot DOOR =
  "  button options.tip style=paper x=36 y=4 w=36 h=24\n"
  "    image options.tip.mark style=ink frame=mark.round:0,0 x=4 y=4 w=16 "
  "h=16\n"
  "    label options.tip.more style=muted size=14 x=22 y=5 w=12 h=16 "
  "text=\"▾\"\n"
  "  label options.tip.hint visible=false\n";
constexpr STRING::Hot NAMED =
  "  label options.name style=ink size=14 x=36 y=8 w=300 h=16 text=\"{}\"\n";
constexpr STRING::Hot TIPS =
  "panel tip style=clear visible=false z=19 anchor=northwest x=0 y=0 w=280 "
  "h=24\n"
  "  label tip.label style=clear size=14 x=8 y=4 w=264 h=16 wrap=60\n";
constexpr std::string_view PANEL = "panel ", ORIGIN = " x=0 ";
constexpr Float BARE = 40.0f, DOORED = 84.0f;

auto inner(const String &line, Float from) -> String {
  std::istringstream lines(line);
  String made;
  Whole panels = 0;
  for (String one; std::getline(lines, one);) {
    if (one.starts_with(::PANEL)) ++panels;
    if (panels != 1) continue;
    const Whole at = one.find(::ORIGIN);
    if (one.starts_with(::PANEL) && at != String::npos)
      one.replace(at, ::ORIGIN.size(), std::format(" x={:g} ", from));
    made += "  " + one + "\n";
  }
  return made;
}

}  // namespace

auto PHOTO::VIEWS::OPTIONS::from(const Head &head) -> Float {
  return head.tipped ? ::DOORED : ::BARE;
}

auto PHOTO::VIEWS::OPTIONS::page(const Head &head, const String &line)
  -> String {
  String made = std::format(::HEAD, GROUND, head.mark);
  if (head.tipped) made += ::DOOR;
  made += line.empty() ? std::format(::NAMED, head.name)
                       : ::inner(line, from(head));
  return made + ::TIPS;
}
