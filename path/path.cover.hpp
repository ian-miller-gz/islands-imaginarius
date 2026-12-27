// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "../work.hpp"
#include "path.hpp"

namespace PHOTO::PATH {

enum Winding { NONZERO, EVEN };

struct Edge {
  double x = 0, y = 0, slope = 0, end = 0;
  Integer way = 1;
};

struct Edges {
  Vector<Edge> edges;
  Integer top = 0;
  Vector<Whole> seats, first;
};

auto edges(const Flat &flat) -> Edges;

void cover(
  const Edges &edges, Winding winding, const PICTURE::Window &window,
  Flag smooth, Vector<Float> &rows);

using Hands = std::function<Flag(Whole parts, const WORK::Part &part)>;

auto cover(
  const Flat &flat, Winding winding, PICTURE::Size size, Flag smooth,
  const Hands &hands = {}) -> PICTURE::Cover;

}  // namespace PHOTO::PATH
