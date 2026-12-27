// SPDX-License-Identifier: AGPL-3.0-or-later
#include <iterator>

#include "crop.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VIEWS::CROP::act;
using VIEWS::CROP::Stand;

enum { FREE, ORIGINAL };

struct Ratio {
  STRING::Hot word = "";
  double w = 0, h = 1;
  Whole other = 0;
};
constexpr Ratio RATIOS[] = {
  {"free", 0, 1, 0},  {"original", 0, 1, 1}, {"1:1", 1, 1, 2},
  {"5:4", 5, 4, 4},   {"4:5", 4, 5, 3},      {"4:3", 4, 3, 6},
  {"3:4", 3, 4, 5},   {"7:5", 7, 5, 8},      {"5:7", 5, 7, 7},
  {"3:2", 3, 2, 10},  {"2:3", 2, 3, 9},      {"16:9", 16, 9, 12},
  {"9:16", 9, 16, 11}};

}  // namespace

auto PHOTO::VIEWS::CROP::ratios() -> Vector<STRING::Hot> {
  Vector<STRING::Hot> words;
  for (const ::Ratio &one : ::RATIOS) words.push_back(one.word);
  return words;
}

auto PHOTO::VIEWS::CROP::ratio(const Shape &shape, PICTURE::Size size)
  -> double {
  if (shape.ratio == ::FREE || shape.ratio >= std::size(::RATIOS)) return 0;
  const ::Ratio &one = ::RATIOS[shape.ratio];
  if (shape.ratio != ::ORIGINAL) return one.w / one.h;
  if (size.w == 0 || size.h == 0) return 0;
  const double whole = double(size.w) / double(size.h);
  return shape.swapped ? 1 / whole : whole;
}

void PHOTO::VIEWS::CROP::swap() {
  if (act().document == 0 || act().pulled) return;
  const auto &[crop, shape, seat] = act().now;
  Shape made{::RATIOS[shape.ratio].other, shape.swapped};
  if (shape.ratio == ::ORIGINAL) made.swapped = !shape.swapped;
  const double held = ratio(made, act().size);
  Stand stand = followed(
    act().now,
    TOOLS::CROP::shaped(crop, held > 0 ? held : crop.h / crop.w, act().size));
  stand.shape = made;
  change(stand);
}
