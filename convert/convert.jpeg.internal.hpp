// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <span>

#include "convert.jpeg.hpp"
#include "convert.jpeg.table.hpp"

namespace PHOTO::CONVERT::JPEG {

struct Plane {
  Whole name = 0, across = 1, down = 1;
  Whole shares = 0;
  Whole wide = 0, high = 0;
  Whole columns = 0, rows = 0;
  std::unique_ptr<std::uint8_t[]> pixels;
};

struct Scan {
  std::array<Whole, 3> planes{}, first{}, rest{};
  Whole count = 0, from = 0, to = CELLS - 1, high = 0, low = 0;
};

struct Frame {
  PICTURE::Size size;
  Flag later = false;
  Vector<Plane> planes;
  Whole across = 1, down = 1;
  Whole columns = 0, rows = 0;
  Whole again = 0;
  std::array<std::array<Float, CELLS>, 4> shares{};
  std::array<std::array<Table, 4>, 2> tables;
};

struct Course {
  std::span<const std::uint8_t> file;
  Whole at = 0;
};
enum Met { SCANNED, ENDED, STRANGE };

auto met(Course &course, Frame &frame, Scan &scan) -> Met;

auto step(Whole at) -> Whole;

struct Cells {
  Whole from = 0, count = 0;
  std::array<Vector<std::int16_t>, 3> planes;
};

void stand(Cells &cells, const Frame &frame, Whole count);

struct Walk;

auto begun(const Course &course, const Frame &frame, const Scan &scan)
  -> std::shared_ptr<Walk>;

auto walked(Walk &walk, Cells &cells) -> Flag;

auto passed(const Walk &walk) -> Whole;

void waved(
  const std::int16_t *cells, const std::array<Float, CELLS> &shares,
  std::uint8_t *to, Whole wide);

void drawn(Frame &frame, Cells &cells, Whole row);

void coloured(const Frame &frame, Whole from, Whole to, Byte *rgba);

}  // namespace PHOTO::CONVERT::JPEG
