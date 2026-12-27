// SPDX-License-Identifier: AGPL-3.0-or-later
#include "raised.canvas.hpp"

#include <optional>

#include "raised.internal.hpp"

namespace {
using namespace PHOTO::VIEWS;

std::optional<ROOM::Box> last;
auto (*canvas)() -> ROOM::Box = nullptr;

}  // namespace

auto PHOTO::VIEWS::RAISED::offer(auto (*canvas)() -> ROOM::Box) -> Flag {
  ::canvas = canvas;
  return true;
}

void PHOTO::VIEWS::RAISED::carry(const ROOM::Box &box) { ::last = box; }

auto PHOTO::VIEWS::RAISED::spread(Float wide, Float deep) -> ROOM::Box {
  if (::last) return instead(*::last, wide, deep, room());
  const ROOM::Box board = ::canvas == nullptr ? room() : ::canvas();
  return seat(board, wide, deep, room(), CANVAS);
}
