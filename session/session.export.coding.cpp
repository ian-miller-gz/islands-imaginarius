// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.export.coding.hpp"

#include <algorithm>
#include <atomic>
#include <cmath>

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION::EXPORT;
namespace FORMATS = PHOTO::EXPORT;

void begun(Coding &coding, const FORMATS::Format &format) {
  Plate &plate = *coding.sized;
  if (format.clear && !plate.read) read(plate);
  coding.writer = format.begin(
    {.size = plate.picture.size,
     .dots = coding.picture.dots,
     .quality = coding.choice.quality,
     .clear = plate.clear,
     .colours = plate.colours});
}

auto layered(
  const Coding &coding, const FORMATS::Format &format, const WORK::Share &share,
  Vector<Byte> &out, THREADS::Shared<Float> &done) -> Flag {
  std::atomic<Whole> count{0};
  const auto counted = [&](Whole parts, const WORK::Part &part) {
    return share(parts, [&](Whole one) {
      if (!part(one)) return false;
      done = Float(++count) / Float(parts);
      return true;
    });
  };
  return format.layered(coding.picture, counted, out);
}

auto rowed(Coding &coding, const WORK::Share &share, Vector<Byte> &out)
  -> Flag {
  const Plate &plate = *coding.sized;
  const Whole high = plate.picture.size.h;
  const Whole count = std::min(FORMATS::BAND, high - coding.row);
  const auto band = rows(plate, coding.row, count);
  if (!coding.writer.add(band, share, out)) return false;
  coding.row += count;
  return coding.row == high && coding.writer.end(share, out);
}

}  // namespace

auto PHOTO::SESSION::EXPORT::turn(
  Coding &coding, const WORK::Share &share, Vector<Byte> &out,
  THREADS::Shared<Float> &done) -> Flag {
  const FORMATS::Format *format = FORMATS::format(coding.choice.format);
  if (format->layered != nullptr)
    return ::layered(coding, *format, share, out, done);
  if (!plated(coding, share, done)) return false;
  if (!coding.writer.add) {
    coding.from = done;
    ::begun(coding, *format);
  }
  const Flag whole = ::rowed(coding, share, out);
  const Float high = Float(coding.sized->picture.size.h);
  done = coding.from + (1.0f - coding.from) * Float(coding.row) / high;
  return whole;
}

auto PHOTO::SESSION::EXPORT::sides(PICTURE::Size size, const Choice &choice)
  -> PICTURE::Size {
  const FORMATS::Format *format = FORMATS::format(choice.format);
  if (format != nullptr && format->layered != nullptr) return size;
  const auto side = [&](Whole one) {
    const double made = double(one) * double(choice.percent) / double(FULL);
    return Whole(std::max(1.0, std::round(made)));
  };
  return {side(size.w), side(size.h)};
}
