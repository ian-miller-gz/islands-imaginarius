// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <island/window/backend.hpp>

#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::TOOLS::HANDLES;

auto side(const Corners &corners, Part part) -> Whole {
  const Spot &from = corners[part / 2], &to = corners[(part / 2 + 1) % 4];
  return std::abs(to.x - from.x) > std::abs(to.y - from.y) ? WINDOW::DOWN
                                                           : WINDOW::ACROSS;
}

}  // namespace

void PHOTO::VIEWS::HANDLES::wear(Whole region, Part part, const Box &box) {
  const GUI::Handle page = SPLIT::GET::page(region);
  if (part == INSIDE || part == MIDDLE) return GUI::wear(page, WINDOW::MOVE);
  if (part < INSIDE && part % 2 == 1)
    GUI::wear(page, ::side(box.corners, part));
}
