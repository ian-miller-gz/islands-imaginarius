// SPDX-License-Identifier: AGPL-3.0-or-later
#include "align.hpp"

#include <algorithm>
#include <cmath>

namespace {
using namespace PHOTO;
using ALIGN::Box;
using ALIGN::Shift;
using PICTURE::Cell;
using PICTURE::Window;

constexpr Whole FEWEST = 3;
constexpr double HALF = 0.5;

struct Side {
  Integer from = 0, to = 0;
};

auto side(const Window &window, ALIGN::Axis axis) -> Side {
  const auto &[from, to] = window;
  return axis == ALIGN::ACROSS ? Side{from.x, to.x} : Side{from.y, to.y};
}

auto along(Integer by, ALIGN::Axis axis) -> Cell {
  return axis == ALIGN::ACROSS ? Cell{by, 0} : Cell{0, by};
}

auto way(const Side &box, const Side &frame, Whole place) -> Integer {
  if (place == 0) return frame.from - box.from;
  if (place == 2) return frame.to - box.to;
  return Integer(std::floor(
    double(frame.from + frame.to - box.from - box.to) * ::HALF + ::HALF));
}

void moved(Vector<Shift> &shifts, const Box &box, Cell by) {
  if (!box.held && by != Cell{}) shifts.push_back({box.layer, by});
}

}  // namespace

auto PHOTO::ALIGN::aligned(
  const Vector<Box> &boxes, const Window &frame, Edge edge) -> Vector<Shift> {
  const Axis axis = edge < TOP ? ACROSS : DOWN;
  const Whole place = Whole(edge) % Whole(TOP);
  Vector<Shift> shifts;
  for (const Box &box : boxes) {
    const Integer by =
      ::way(::side(box.window, axis), ::side(frame, axis), place);
    ::moved(shifts, box, ::along(by, axis));
  }
  return shifts;
}

auto PHOTO::ALIGN::distributed(const Vector<Box> &boxes, Axis axis)
  -> Vector<Shift> {
  if (boxes.size() < ::FEWEST) return {};
  Vector<Box> row = boxes;
  std::ranges::stable_sort(row, {}, [axis](const Box &box) {
    const auto [from, to] = ::side(box.window, axis);
    return from + to;
  });
  Integer filled = 0;
  for (const Box &box : row)
    filled += ::side(box.window, axis).to - ::side(box.window, axis).from;
  const Integer first = ::side(row.front().window, axis).from;
  const Integer last = ::side(row.back().window, axis).to;
  const double gap = double(last - first - filled) / double(row.size() - 1);
  Vector<Shift> shifts;
  double at = double(first);
  for (const Box &box : row) {
    const auto [from, to] = ::side(box.window, axis);
    ::moved(shifts, box, ::along(Integer(std::llround(at)) - from, axis));
    at += double(to - from) + gap;
  }
  return shifts;
}
