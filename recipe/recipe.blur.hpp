// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.reader.hpp"

namespace PHOTO::RECIPE::BLUR {

struct Plane {
  Whole w = 0, h = 0;
  Vector<Float> cells;
};

auto times(Float sigma) -> Whole;

auto left(Float sigma, Whole times) -> Float;

auto weights(Float sigma) -> Vector<Float>;

void across(Plane &plane, const Vector<Float> &weights);
void down(Plane &plane, const Vector<Float> &weights);

void box(Plane &plane, Float radius);

auto halved(const Plane &plane, Whole times) -> Plane;

void enlarged(const Plane &from, Whole times, Plane &to);

void coarse(
  Reader &from, Whole times, const PICTURE::Window &window, Field &to);

void enlarged(const Field &from, Whole times, Field &to);

void gaussian(Plane &plane, Float sigma);

void gaussian(Reader &from, Float sigma, Field &to);
void box(Reader &from, Float radius, Field &to);

void each(Field &field, const std::function<void(Plane &plane)> &act);

auto grown(const PICTURE::Window &window, Whole times, Whole halo)
  -> PICTURE::Window;

auto grain(Integer x, Integer y) -> Float;

void grained(Field &field);

auto shrunk(Float length, Whole level) -> Float;

}  // namespace PHOTO::RECIPE::BLUR
