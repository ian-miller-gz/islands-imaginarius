// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <memory>
#include <string>

#include "psd.read.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole SHORT = 2, EIGHT = 8;

}  // namespace

auto PHOTO::PSD::channels(const File &file) -> Vector<Packed> {
  Body body = file.whole;
  const Whole method = whole(body, ::SHORT), high = file.size.h;
  if (method > RUNS) return {};
  const PICTURE::Window window = PICTURE::window(file.size);
  Body lengths;
  if (method == RUNS) lengths = part(body, file.channels * high * ::SHORT);
  Vector<Packed> made;
  while (made.size() < file.channels && body.good && lengths.good) {
    Packed one{.room = window, .method = method, .depth = file.depth};
    Whole count = file.size.w * high * file.depth / ::EIGHT;
    if (method == RUNS) {
      one.counts = part(lengths, high * ::SHORT);
      Body rows = one.counts;
      count = 0;
      for (Whole row = 0; row < high; ++row) count += whole(rows, ::SHORT);
    }
    one.bytes = part(body, count);
    if (one.bytes.good) made.push_back(one);
  }
  return made;
}

void PHOTO::PSD::saved(
  const File &file, const Notes &notes, Flag clear, Read &read) {
  const Whole colours = file.mode == RGB ? COLOURS : 1;
  if (file.mode != RGB && file.mode != GREY) return;
  const Whole before = colours + clear;
  if (file.channels <= before) return;
  const Vector<Packed> all = channels(file);
  const PICTURE::Window window = PICTURE::window(file.size);
  for (Whole at = before; at < all.size(); ++at) {
    Plane plane;
    if (!unpacked(all[at], window, plane)) return;
    const Whole name = at - colours;
    const String other = "Alpha " + std::to_string(at - before + 1);
    PICTURE::Selection mask =
      PICTURE::selection(shaded(file.size, window, plane, 0));
    if (!mask) continue;
    read.picture.saved.push_back(
      {name < notes.names.size() ? notes.names[name] : other, mask});
  }
}
