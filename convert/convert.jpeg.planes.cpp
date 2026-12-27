// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "convert.jpeg.read.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::CONVERT::JPEG;

constexpr Whole MOST = 4, DEEPEST = 13;

auto parts(Whole count, Whole by) -> Whole { return (count + by - 1) / by; }

auto even(Whole most, Whole own) -> Flag {
  return own != 0 && own <= ::MOST && most % own == 0 && most / own != 3;
}

auto measured(Frame &frame) -> Flag {
  for (const Plane &one : frame.planes) {
    frame.across = std::max(frame.across, one.across);
    frame.down = std::max(frame.down, one.down);
  }
  frame.columns = ::parts(frame.size.w, SIDE * frame.across);
  frame.rows = ::parts(frame.size.h, SIDE * frame.down);
  for (Plane &one : frame.planes) {
    if (!::even(frame.across, one.across) || !::even(frame.down, one.down))
      return false;
    one.wide = ::parts(frame.size.w * one.across, frame.across);
    one.high = ::parts(frame.size.h * one.down, frame.down);
    one.columns = frame.columns * one.across;
    one.rows = frame.rows * one.down;
    one.pixels = std::make_unique_for_overwrite<std::uint8_t[]>(
      one.columns * one.rows * CELLS);
  }
  return true;
}

auto spelled(const Vector<Plane> &planes) -> Flag {
  return planes.size() == 3 && planes[0].name == 'R' && planes[1].name == 'G' &&
         planes[2].name == 'B';
}

}  // namespace

auto PHOTO::CONVERT::JPEG::framed(Segment part, Flag later, Frame &frame)
  -> Flag {
  if (part.left() < 6 || !frame.planes.empty() || part.one() != 8) return false;
  frame.size.h = part.two();
  frame.size.w = part.two();
  frame.later = later;
  const Whole count = part.one();
  if (count != 1 && count != 3) return false;
  if (!PICTURE::fits(frame.size) || part.left() < 3 * count) return false;
  for (Whole each = 0; each < count; ++each) {
    Plane plane;
    plane.name = part.one();
    const Whole sides = part.one();
    if (count > 1) plane.across = sides >> 4;
    if (count > 1) plane.down = sides & 0xF;
    plane.shares = part.one();
    if (plane.shares >= ::MOST || sides == 0) return false;
    frame.planes.push_back(std::move(plane));
  }
  return !::spelled(frame.planes) && ::measured(frame);
}

auto PHOTO::CONVERT::JPEG::scanned(Segment part, const Frame &frame, Scan &scan)
  -> Flag {
  scan.count = part.left() == 0 ? 0 : part.one();
  if (scan.count == 0 || scan.count > frame.planes.size()) return false;
  if (part.left() < 2 * scan.count + 3) return false;
  for (Whole each = 0; each < scan.count; ++each) {
    const auto found =
      std::ranges::find(frame.planes, part.one(), &Plane::name);
    const Whole tables = part.one();
    if (found == frame.planes.end()) return false;
    scan.planes[each] = Whole(found - frame.planes.begin());
    scan.first[each] = tables >> 4;
    scan.rest[each] = tables & 0xF;
    if (tables >> 4 >= ::MOST || (tables & 0xF) >= ::MOST) return false;
  }
  const Whole from = part.one(), to = part.one(), bits = part.one();
  if (!frame.later) return true;
  scan.from = from;
  scan.to = to;
  scan.high = bits >> 4;
  scan.low = bits & 0xF;
  const Flag lone = from == 0 ? to == 0 : scan.count == 1 && to >= from;
  return lone && to < CELLS && scan.low <= ::DEEPEST;
}
