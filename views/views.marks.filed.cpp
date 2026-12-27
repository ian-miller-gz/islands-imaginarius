// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.marks.hpp"

namespace {
using namespace PHOTO;
using VIEWS::MARKS::Drawing;

auto filed() -> Vector<Drawing> & {
  static Vector<Drawing> rows;
  return rows;
}

}  // namespace

auto PHOTO::VIEWS::MARKS::offer(const Drawing &drawing) -> Flag {
  ::filed().push_back(drawing);
  return true;
}

auto PHOTO::VIEWS::MARKS::offer(std::span<const Drawing> drawings) -> Flag {
  for (const Drawing &drawing : drawings) offer(drawing);
  return true;
}

auto PHOTO::VIEWS::MARKS::GET::drawings() -> const Vector<Drawing> & {
  return ::filed();
}
