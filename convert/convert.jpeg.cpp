// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.jpeg.hpp"

#include <algorithm>

#include "convert.jpeg.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::CONVERT;
using namespace PHOTO::CONVERT::JPEG;
using Told = std::function<void(Float done)>;

constexpr Whole BAND = 16;
constexpr Whole ROWS = 32;

auto streamed(
  Frame &frame, const Course &course, const Scan &scan, const Share &share,
  const Told &told) -> Flag {
  const auto walk = begun(course, frame, scan);
  std::array<Cells, 2> cells;
  for (Cells &one : cells) stand(one, frame, ::BAND);
  for (Whole from = 0, turn = 0; from < frame.rows + ::BAND; from += ::BAND) {
    Cells &now = cells[turn % 2], &old = cells[++turn % 2];
    now.from = std::min(from, frame.rows);
    now.count = std::min(::BAND, frame.rows - now.from);
    Flag good = true;
    const Flag whole = share(old.count + 1, [&](Whole part) {
      if (part > 0)
        drawn(frame, old, part - 1);
      else
        good = walked(*walk, now);
      return true;
    });
    if (!whole || !good) return false;
    told(Float(now.from) / Float(frame.rows));
  }
  return passed(*walk) != 0;
}

auto kept(const Frame &frame, const Course &course, const Scan &scan, Cells &to)
  -> Whole {
  const auto walk = begun(course, frame, scan);
  if (to.count == 0) stand(to, frame, frame.rows);
  to.count = frame.rows;
  return walked(*walk, to) ? passed(*walk) : 0;
}

auto filled(Course course, Frame &frame, const Share &share, const Told &told)
  -> Flag {
  Cells cells;
  while (true) {
    Scan scan;
    const Met one = met(course, frame, scan);
    if (one == STRANGE || (one == ENDED && cells.count == 0)) return false;
    if (one == ENDED) break;
    if (!frame.later && scan.count == frame.planes.size())
      return ::streamed(frame, course, scan, share, told);
    course.at = ::kept(frame, course, scan, cells);
    if (course.at == 0) return false;
    told(Float(course.at) / Float(course.file.size()));
  }
  return share(frame.rows, [&](Whole row) {
    drawn(frame, cells, row);
    return true;
  });
}

}  // namespace

auto PHOTO::CONVERT::JPEG::read(
  const Vector<Byte> &file, const Share &share, const Told &told) -> Image {
  const std::span bytes(
    reinterpret_cast<const std::uint8_t *>(file.data()), file.size());
  if (bytes.size() < 4 || bytes[0] != 0xFF || bytes[1] != 0xD8) return {};
  const auto frame = std::make_unique<Frame>();
  if (!::filled({bytes, 2}, *frame, share, told)) return {};
  const PICTURE::Size size = frame->size;
  Image image{
    size, std::make_unique_for_overwrite<Byte[]>(size.w * size.h * 4)};
  const Flag whole = share((size.h + ::ROWS - 1) / ::ROWS, [&](Whole part) {
    const Whole from = part * ::ROWS;
    coloured(*frame, from, std::min(from + ::ROWS, size.h), image.rgba.get());
    return true;
  });
  return whole ? std::move(image) : Image{};
}
