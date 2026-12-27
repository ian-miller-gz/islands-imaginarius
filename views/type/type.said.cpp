// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "type.hpp"

using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace LETTERS = RECIPE::LETTERS;

auto PHOTO::VIEWS::TYPING::GET::document() -> Whole {
  return stands() ? act().document : 0;
}

auto PHOTO::VIEWS::TYPING::GET::said() -> String {
  if (document() == 0) return "typing nothing";
  const Act &now = act();
  String words = now.edit.now.words;
  for (Whole at = 0; (at = words.find('\n', at)) != String::npos;)
    words.replace(at, 1, "\\n");
  return std::format(
    "typing \"{}\" caret {} mark {} layer {} rows {} font {}, {} size {:g}",
    words, now.edit.now.at, now.edit.now.mark, now.layer, now.laid.rows.size(),
    word(*now.rule, LETTERS::FAMILY), word(*now.rule, LETTERS::STYLE),
    RECIPE::VECTOR::number(*now.rule, "size"));
}
