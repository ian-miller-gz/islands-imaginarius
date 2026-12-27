// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include "../recipe.hpp"
#include "../viewport.hpp"
#include "../work.hpp"

namespace PHOTO::TOOLS::LIQUIFY {

constexpr Whole PITCH = 4;
constexpr Whole KNOTS = 16;

enum Way { WARP, RECONSTRUCT, TWIRL, PUCKER, BLOAT, PUSH, FREEZE, THAW };

struct Nodes {
  std::array<Float, KNOTS * KNOTS> x{}, y{}, frozen{};
  Whole number = 0;
};
using Knot = std::shared_ptr<const Nodes>;

struct Mesh {
  PICTURE::Size size;
  Vector<Knot> knots;
};

auto mesh(PICTURE::Size size) -> Mesh;

auto across(const Mesh &mesh) -> Whole;

struct Shift {
  Float x = 0, y = 0, frozen = 0;
};

auto shift(const Mesh &mesh, Float x, Float y) -> Shift;

struct Tip {
  Way way = WARP;
  Float size = 200;
  Float density = 50, pressure = 50;
  Flag back = false;
};

struct Act {
  Mesh mesh;
  Vector<Mesh> past, future;
  Flag pressed = false;
  Tip tip;
  VIEWPORT::Point at;
  Float carried = 0;
};

void press(
  Act &act, const Tip &tip, VIEWPORT::Point at, const WORK::Share &share);

void pull(
  Act &act, VIEWPORT::Point to, Float seconds, const WORK::Share &share);

void lift(Act &act);

void drop(Act &act);

auto undo(Act &act) -> Flag;
auto redo(Act &act) -> Flag;

auto restore(Act &act) -> Flag;

auto touched(const Mesh &mesh) -> PICTURE::Window;

auto gather(const Mesh &mesh) -> RECIPE::Gather;

}  // namespace PHOTO::TOOLS::LIQUIFY
