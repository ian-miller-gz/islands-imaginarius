// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <set>

#include "picture.hpp"

namespace PHOTO::PICTURE::TREE {

struct Span {
  Whole from = 0, count = 0;
};

auto span(const Picture &picture, Whole layer) -> Span;

auto depth(const Picture &picture, Whole layer) -> Whole;

auto shown(const Picture &picture, Whole layer) -> Flag;
auto shown(const Picture &picture, const Layer &layer) -> Flag;

auto base(const Picture &picture, Whole layer) -> Whole;

auto agreed(const Picture &picture) -> Flag;

auto roots(const Picture &picture, const Vector<Whole> &layers)
  -> Vector<Whole>;

auto chosen(const Picture &picture) -> Vector<Whole>;

auto group(const Picture &picture, Whole layer) -> Whole;

struct Line {
  Whole layer = 0, depth = 0;
  Whole members = 0;
  Flag folded = false;
  auto operator==(const Line &) const -> Flag = default;
};

auto lines(const Picture &picture, const std::set<Whole> &folded)
  -> Vector<Line>;

}  // namespace PHOTO::PICTURE::TREE
