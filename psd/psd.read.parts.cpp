// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "psd.read.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole NUMBER = 4, SHORT = 2, ZEROS = 6;
constexpr Whole LANES = 56;
constexpr Whole HALF = 8, WORD = 16;
constexpr double PARTS = 65536;
constexpr Float LEAST = 1.0f, MOST = 9600.0f;
constexpr Whole MANY = 4096;

auto judged(const File &file) -> Fault {
  if (!file.whole.good || file.size.w == 0 || file.size.h == 0) return TORN;
  if (file.channels == 0 || file.channels > ::LANES) return TORN;
  if (file.depth != ::HALF && file.depth != ::WORD) return STRANGE;
  return PICTURE::fits(file.size) ? GOOD : LARGE;
}

auto guides(Body body) -> Vector<PICTURE::Guide> {
  static_cast<void>(raw(body, 3 * ::NUMBER));
  Vector<PICTURE::Guide> made;
  Whole count = std::min(whole(body, ::NUMBER), ::MANY);
  for (; count > 0 && left(body) > ::NUMBER; --count) {
    const Float at = Float(integer(body, ::NUMBER)) / Float(GUIDED);
    made.push_back({whole(body, 1) == 0, at});
  }
  return made;
}

void noted(Notes &notes, Whole number, Body body) {
  if (number == RESOLUTION) {
    const Float dots = Float(double(whole(body, ::NUMBER)) / ::PARTS);
    if (dots >= ::LEAST && dots <= ::MOST) notes.dots = dots;
  }
  if (number == GUIDES) notes.guides = ::guides(body);
  if (number == AIMED) notes.aimed = whole(body, ::SHORT);
  const Flag broad = number == WIDENAMES;
  if (!broad && (number != NAMES || !notes.names.empty())) return;
  notes.names.clear();
  while (left(body) > 0)
    notes.names.push_back(broad ? wide(body) : text(body, whole(body, 1)));
}

}  // namespace

auto PHOTO::PSD::opened(const Bytes &bytes) -> File {
  File file;
  Body all = body(bytes);
  const Flag own = text(all, ::NUMBER) == SIGN;
  if (!own || whole(all, ::SHORT) != 1) {
    file.fault = STRANGE;
    return file;
  }
  static_cast<void>(raw(all, ::ZEROS));
  file.channels = whole(all, ::SHORT);
  file.size.h = whole(all, ::NUMBER);
  file.size.w = whole(all, ::NUMBER);
  file.depth = whole(all, ::SHORT);
  file.mode = whole(all, ::SHORT);
  for (Body *one : {&file.colours, &file.resources, &file.layers})
    *one = part(all, whole(all, ::NUMBER));
  file.whole = all;
  file.fault = ::judged(file);
  return file;
}

auto PHOTO::PSD::notes(Body body) -> Notes {
  Notes notes;
  while (left(body) > ::NUMBER) {
    static_cast<void>(raw(body, ::NUMBER));
    const Whole number = whole(body, ::SHORT), name = whole(body, 1);
    static_cast<void>(raw(body, name + (name + 1) % ::SHORT));
    const Whole count = whole(body, ::NUMBER);
    const Body one = part(body, count);
    if (left(body) > 0 && count % ::SHORT != 0) static_cast<void>(raw(body, 1));
    if (one.good) ::noted(notes, number, one);
  }
  return notes;
}
