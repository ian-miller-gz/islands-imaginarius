// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../cartridge.hpp"
#include "resample.frame.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;
using namespace PHOTO::RESAMPLE::FRAMES;

template <class Make>
void made(const Frame &frame, const Make &make) {
  const PICTURE::Size size = frame.want.size;
  frame.share(PICTURE::tiles(size), [&](Whole tile) {
    thread_local Places places;
    frame.way(PICTURE::corner(size, tile), 0, places);
    make(tile, places);
    return true;
  });
}

auto near(double one, double other) -> Flag {
  return std::abs(one - other) < 1e-9 * (1 + std::abs(other));
}

}  // namespace

auto PHOTO::RESAMPLE::FRAMES::begin(
  PICTURE::Size from, const Want &want, const WORK::Share &share) -> Frame {
  Frame frame{from, want, share, false, way(want.lie), want.reading};
  frame.flat =
    std::ranges::equal(want.lie.rows, scaled(from, want.size).rows, ::near);
  if (!frame.flat && exact(want.lie)) frame.reading = PICTURE::NEAREST;
  return frame;
}

auto PHOTO::RESAMPLE::FRAMES::depth(const Frame &frame) -> Whole {
  if (frame.reading == PICTURE::NEAREST) return 0;
  const auto &rows = inverse(frame.want.lie).rows;
  const double across = std::hypot(rows[0], rows[3]);
  const double down = std::hypot(rows[1], rows[4]);
  const double least = frame.flat ? std::min(across, down) / 2 : across;
  const double step = std::max(1.0, least + 1e-9);
  return std::min<Whole>(Whole(std::log2(step)), COMPOSITE::HALVES);
}

auto PHOTO::RESAMPLE::FRAMES::laid(const Frame &frame, Planes from)
  -> PICTURE::Tiles {
  const PICTURE::Size size = frame.want.size;
  if (from.empty() || !from.front().table) return {size, nullptr};
  if (frame.flat) return sized(from, size, frame.reading, frame.share);
  Vector<PICTURE::Patch> patches(PICTURE::tiles(size));
  ::made(frame, [&](Whole tile, const Places &places) {
    patches[tile] = {
      tile, PICTURE::cut(read(from, places, frame.reading), size, tile)};
  });
  return PICTURE::with({size, nullptr}, patches);
}

auto PHOTO::RESAMPLE::FRAMES::laid(const Frame &frame, Covers from)
  -> PICTURE::Cover {
  const PICTURE::Size size = frame.want.size;
  if (frame.flat) return sized(from, size, frame.reading, frame.share);
  const Flag still = frame.reading == PICTURE::NEAREST;
  Vector<PICTURE::Dab> dabs(PICTURE::tiles(size));
  ::made(frame, [&](Whole tile, const Places &places) {
    dabs[tile] = {
      tile, shade(from, places, still ? PICTURE::NEAREST : PICTURE::BILINEAR)};
  });
  return PICTURE::with(PICTURE::Cover{size, from.front().rest, nullptr}, dabs);
}

auto PHOTO::RESAMPLE::FRAMES::longer(const Frame &frame) -> Float {
  const auto &[a, b, c, d, e, f, g, h, i] = frame.want.lie.rows;
  return Float(std::sqrt(std::abs(a * e - b * d)) / std::abs(i));
}
