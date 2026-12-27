// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "recipe.halo.hpp"
#include "recipe.median.internal.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Window;
using RECIPE::Field;
using RECIPE::MEDIAN::Byte;
using RECIPE::MEDIAN::Bytes;
using RECIPE::MEDIAN::ROOM;

constexpr Float CLEAR = 0.5f / 255.0f;

auto start(const Field &from, const Window &window, Whole row) -> Whole {
  const Window &all = from.window;
  const Whole down = Whole(window.from.y - all.from.y) + row;
  return down * Whole(all.to.x - all.from.x) +
         Whole(window.from.x - all.from.x);
}

void straighten(const Field &from, Whole start, Whole at, Bytes &to) {
  const std::array planes = {&from.red, &from.green, &from.blue};
  const Float *alpha = &from.alpha[start];
  for (Whole x = 0; x < to.wide; ++x) {
    to.counted[at + x] = alpha[x] < CLEAR ? 0 : 1;
    to.whole = to.whole && alpha[x] >= CLEAR;
  }
  for (Whole channel = 0; channel < planes.size(); ++channel) {
    const Float *plane = &(*planes[channel])[start];
    Byte *made = &to.planes[channel][at];
    for (Whole x = 0; x < to.wide; ++x) {
      const Float part = alpha[x] < CLEAR ? 0.0f : plane[x] / alpha[x];
      made[x] = Byte(std::clamp(part, 0.0f, 1.0f) * 255.0f + 0.5f);
    }
  }
}

auto straight(const Field &from, const Window &window) -> Bytes {
  Bytes made;
  made.wide = Whole(window.to.x - window.from.x);
  made.deep = Whole(window.to.y - window.from.y);
  const Whole count = made.wide * made.deep;
  made.counted.resize(count);
  for (Vector<Byte> &plane : made.planes) plane.resize(count + ROOM);
  for (Whole row = 0; row < made.deep; ++row)
    ::straighten(from, ::start(from, window, row), row * made.wide, made);
  return made;
}

}  // namespace

void PHOTO::RECIPE::MEDIAN::laid(const Field &from, Whole radius, Field &to) {
  const Bytes given = ::straight(from, grown(to.window, radius));
  const Whole count = to.alpha.size(), wide = given.wide - 2 * radius;
  for (Whole row = 0; row * wide < count; ++row)
    std::copy_n(
      &from.alpha[::start(from, to.window, row)], wide, &to.alpha[row * wide]);
  Vector<Byte> made(count + ROOM);
  const std::array planes = {&to.red, &to.green, &to.blue};
  for (Whole channel = 0; channel < planes.size(); ++channel) {
    if (radius == 1 && given.whole)
      sorted(given, channel, made.data());
    else
      counted(given, channel, radius, made.data());
    for (Whole at = 0; at < count; ++at)
      (*planes[channel])[at] = Float(made[at]) / 255.0f * to.alpha[at];
  }
}
