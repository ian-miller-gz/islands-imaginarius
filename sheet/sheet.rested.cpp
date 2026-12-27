// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "sheet.values.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SHEET;

constexpr Float FULL = 255;
constexpr Whole CHANNELS = 4;

auto counted(const Values &values, Whole at, Float least) -> Whole {
  if (at >= values.size()) return 0;
  const Float count = std::round(values[at]);
  return count >= least && count <= Float(STOPS) ? Whole(count) : 0;
}

auto coloured(Float number) -> Values {
  const Whole bits = Whole(number);
  return {
    Float(bits >> 16 & 0xff), Float(bits >> 8 & 0xff), Float(bits & 0xff),
    ::FULL};
}

}  // namespace

auto PHOTO::SHEET::rested(const Field &field, Whole page) -> Values {
  const Float value =
    page < field.rests.size() ? field.rests[page] : field.resting;
  switch (field.kind) {
    case COLOUR:
      return ::coloured(value);
    case CURVE:
      return {2, 0, 0, ::FULL, ::FULL};
    case RAMP:
      return {2, 0, 0, 0, 0, 100, 255, 255, 255, 2, 0, 100, 100, 100};
    case PAGES:
    case BOARD:
    case ACT:
    case CELL:
      return {};
    default:
      return {value};
  }
}

auto PHOTO::SHEET::length(const Field &field, const Values &values, Whole at)
  -> Whole {
  if (field.kind == CURVE) {
    const Whole knots = ::counted(values, at, 2);
    return knots == 0 ? 0 : 1 + knots * 2;
  }
  if (field.kind != RAMP) return rested(field, 0).size();
  const Whole stops = ::counted(values, at, 1);
  const Whole second = at + 1 + stops * ::CHANNELS;
  const Whole fades = ::counted(values, second, 1);
  return stops * fades == 0 ? 0 : second + 1 + fades * 2 - at;
}
