// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "recipe.type.hpp"

using namespace PHOTO;
using namespace PHOTO::RECIPE;

auto PHOTO::RECIPE::LETTERS::aligned(
  const PICTURE::Rule &rule, FONTS::Align align) -> PICTURE::Rule {
  const Float before = told(*rule, "align");
  const PICTURE::Rule made = VECTOR::with(rule, "align", {Float(align)});
  if (told(*rule, "wide") > 0 || before == Float(align)) return made;
  double wide = 0;
  for (const FONTS::Row &row : laid(*rule).rows) wide = std::max(wide, row.w);
  const Float by = Float(wide) * (Float(align) - before) / 2;
  const PATH::Turn turn = LETTERS::turn(*rule);
  return VECTOR::moved(made, by * Float(turn.a), by * Float(turn.b));
}
