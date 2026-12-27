// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <string_view>

#include "raised/raised.hpp"

namespace PHOTO::VIEWS::BAR {

struct Word {
  STRING::Hot menu = "";
  STRING::Hot button = "";
  Char letter = 0;
};
constexpr Word WORDS[] = {
  {"file", "bar.file", 'F'},     {"edit", "bar.edit", 'E'},
  {"image", "bar.image", 'I'},   {"layer", "bar.layer", 'L'},
  {"type", "bar.type", 'Y'},     {"select", "bar.select", 'S'},
  {"filter", "bar.filter", 'T'}, {"view", "bar.view", 'V'},
  {"window", "bar.window", 'W'}, {"help", "bar.help", 'H'}};

constexpr auto at(std::string_view menu) -> RAISED::Control {
  const std::string_view word = menu.substr(0, menu.find('.'));
  for (const Word &one : WORDS)
    if (word == one.menu) return {"photo", one.button};
  return {};
}

void raise(STRING::Hot menu);

}  // namespace PHOTO::VIEWS::BAR
