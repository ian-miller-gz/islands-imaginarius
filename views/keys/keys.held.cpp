// SPDX-License-Identifier: AGPL-3.0-or-later
#include "keys.hpp"

#include <algorithm>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

struct Held {
  STRING::Hot area = "", act = "", key = "";
};
constexpr Held HELD[] = {
  {"Tools", "Straighten a crop", "Ctrl"},
  {"Tools", "Swap sides of a crop", "X"},
  {"Tools", "Next tool of a button", "Shift+letter"},
  {"Paint", "Straight line or square", "Shift"},
  {"Paint", "Size and hardness", "Right drag"},
  {"Paint", "Opacity", "0 to 9"},
  {"Paint", "Flow", "Shift+0 to 9"},
  {"Paint", "Pick a colour", "Alt"},
  {"Paint", "Set the source", "Alt"},
  {"Paint", "Swap Dodge and Burn", "Alt"},
  {"Paint", "Swap Blur and Sharpen", "Alt"},
  {"Paint", "Erase to history", "Alt"},
  {"Paint", "Move the shape", "Space"},
  {"Select", "Place", "Enter"},
  {"Select", "Add", "Shift"},
  {"Select", "Subtract", "Alt"},
  {"Select", "Intersect", "Shift+Alt"},
  {"Select", "Use Move", "Ctrl"},
  {"Select", "Move a copy", "Ctrl+Alt"},
  {"Layers", "Show one alone", "Alt"},
  {"View", "Hand", "Space"},
  {"View", "Scroll across", "Shift+Wheel"},
  {"View", "Zoom", "Ctrl+Wheel, Alt+Wheel"},
  {"Edit", "Keep the text", "Ctrl+Enter, Escape"},
  {"Program", "Full screen", "F11"}};

const Flag filed = std::ranges::all_of(::HELD, [](const Held &one) {
  return HEARING::offer(
    HEARING::Act{{.area = one.area, .act = one.act, .held = one.key}});
});

}  // namespace
