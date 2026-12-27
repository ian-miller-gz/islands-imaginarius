// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "convert.jpeg.read.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::CONVERT::JPEG;

constexpr Whole SHARED = 0xDB, CODED = 0xC4, AGAIN = 0xDD, TOLD = 0xEE;
constexpr Whole PLAIN = 0xC0, WIDER = 0xC1, LATER = 0xC2;
constexpr Whole BEGUN = 0xD0, PASS = 0xDA, END = 0xD9, LONE = 0x01;
constexpr Whole MOST = 4, LENGTHS = 16;

auto shared(Segment part, Frame &frame) -> Flag {
  while (part.left() > 0) {
    const Whole head = part.one(), wide = head >> 4 == 0 ? 1 : 2;
    if ((head & 0xF) >= ::MOST || part.left() < CELLS * wide) return false;
    for (Whole at = 0; at < CELLS; ++at)
      frame.shares[head & 0xF][step(at)] =
        Float(int(wide == 1 ? part.one() : part.two()));
  }
  return true;
}

auto coded(Segment part, Frame &frame) -> Flag {
  while (part.left() > 0) {
    const Whole head = part.one();
    if (head >> 4 > 1 || (head & 0xF) >= ::MOST || part.left() < ::LENGTHS)
      return false;
    Whole count = ::LENGTHS;
    for (const std::uint8_t one : part.rest().first(::LENGTHS))
      count += Whole(one);
    if (part.left() < count) return false;
    Table &table = frame.tables[head >> 4][head & 0xF];
    if (!built(part.rest().first(count), table)) return false;
    part.at += count;
  }
  return true;
}

auto plain(Segment part) -> Flag {
  constexpr std::string_view NAME = "Adobe";
  const auto bytes = part.rest();
  const auto same = [](std::uint8_t one, char two) { return char(one) == two; };
  return bytes.size() < 12 ||
         !std::ranges::equal(bytes.first(NAME.size()), NAME, same) ||
         bytes[11] != 0;
}

auto heard(Whole mark, Segment part, Frame &frame) -> Flag {
  if (mark == ::SHARED) return ::shared(part, frame);
  if (mark == ::CODED) return ::coded(part, frame);
  if (mark == ::TOLD) return ::plain(part);
  if (mark == ::AGAIN && part.left() >= 2) frame.again = part.two();
  if (mark == ::PLAIN || mark == ::WIDER || mark == ::LATER)
    return framed(part, mark == ::LATER, frame);
  const Flag other = mark > ::LATER && mark < ::BEGUN;
  return !other;
}

auto marked(Course &course) -> Whole {
  const auto &[file, first] = course;
  for (Whole at = first; at + 1 < file.size(); ++at) {
    const Whole next = Whole(file[at + 1]);
    if (file[at] != 0xFF || next == 0 || next == 0xFF || next == ::LONE)
      continue;
    if (next >= ::BEGUN && next < ::BEGUN + 8) continue;
    course.at = at + 2;
    return next;
  }
  return 0;
}

}  // namespace

auto PHOTO::CONVERT::JPEG::met(Course &course, Frame &frame, Scan &scan)
  -> Met {
  while (true) {
    const Whole mark = ::marked(course);
    if (mark == ::END || mark == 0) return mark == 0 ? STRANGE : ENDED;
    Segment part{course.file, course.at};
    const Whole wide = part.left() < 2 ? 0 : part.two();
    if (wide < 2 || part.left() < wide - 2) return STRANGE;
    part.file = part.file.first(course.at + wide);
    course.at += wide;
    if (mark == ::PASS)
      return PHOTO::CONVERT::JPEG::scanned(part, frame, scan) ? SCANNED
                                                              : STRANGE;
    if (!::heard(mark, part, frame)) return STRANGE;
  }
}
