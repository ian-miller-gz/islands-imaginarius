// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "export.jpeg.internal.hpp"

namespace {
using namespace PHOTO::EXPORT::JPEG;
using PHOTO::PICTURE::Colour;

constexpr Float WHITE = 255.0f, MIDDLE = 128.0f;

void lit(
  const Colour *from, Whole across, Float *light, Float *blue, Float *red) {
  for (Whole x = 0; x < across; ++x) {
    const Float whole = Float(from[x].alpha) / ::WHITE;
    const Float r = ::WHITE + (Float(from[x].red) - ::WHITE) * whole;
    const Float g = ::WHITE + (Float(from[x].green) - ::WHITE) * whole;
    const Float b = ::WHITE + (Float(from[x].blue) - ::WHITE) * whole;
    light[x] = 0.299f * r + 0.587f * g + 0.114f * b - ::MIDDLE;
    blue[x] = -0.168736f * r - 0.331264f * g + 0.5f * b;
    red[x] = 0.5f * r - 0.418688f * g - 0.081312f * b;
  }
}

void halve(Vector<Float> &plane, Whole wide) {
  for (Whole y = 0; y < SIDE; ++y) {
    const Float *one = plane.data() + 2 * y * wide, *two = one + wide;
    Float *to = plane.data() + y * wide / 2;
    for (Whole x = 0; x < wide / 2; ++x)
      to[x] = (one[2 * x] + one[2 * x + 1] + two[2 * x] + two[2 * x + 1]) / 4;
  }
}

}  // namespace

auto PHOTO::EXPORT::JPEG::planes(
  const Colour *from, Whole across, Whole rows, Flag halved) -> Planes {
  const Whole high = halved ? 2 * SIDE : SIDE;
  const Whole wide = (across + high - 1) / high * high;
  Planes made{wide, halved ? wide / 2 : wide, {}, {}, {}};
  for (auto *plane : {&made.light, &made.blue, &made.red}) {
    plane->resize(wide * high);
  }
  for (Whole y = 0; y < high; ++y) {
    const Whole at = y * wide;
    ::lit(
      from + std::min(y, rows - 1) * across, across, &made.light[at],
      &made.blue[at], &made.red[at]);
    for (auto *plane : {&made.light, &made.blue, &made.red})
      std::fill_n(
        plane->data() + at + across, wide - across, (*plane)[at + across - 1]);
  }
  if (halved)
    for (auto *plane : {&made.blue, &made.red}) ::halve(*plane, wide);
  return made;
}
