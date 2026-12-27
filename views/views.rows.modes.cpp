// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../composite.hpp"
#include "views.rows.hpp"

auto PHOTO::VIEWS::ROWS::modes() -> const Vector<STRING::Hot> & {
  static const Vector<STRING::Hot> names = [] {
    Vector<STRING::Hot> made;
    for (const COMPOSITE::Mode &mode : COMPOSITE::modes())
      if (mode.blend != PICTURE::PASS) made.push_back(mode.name);
    return made;
  }();
  return names;
}
