// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "sheet.steps.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SHEET;

constexpr Float HUNDRED = 100;

auto kept(const Field &field, Float value) -> Float {
  return std::min(std::max(value, field.least), field.most);
}

auto last(const Field &field) -> Float {
  return field.reach > 0 ? field.reach : field.most;
}

auto zero(const Field &field) -> Float {
  return -field.least / (field.most - field.least);
}

auto rounded(const Field &field, Float value) -> Float {
  const double fine =
    std::abs(value) >= ::HUNDRED ? 1.0 : std::pow(10.0, field.places);
  return ::kept(field, Float(std::round(value * fine) / fine));
}

}  // namespace

auto PHOTO::SHEET::spans(const Field &field) -> Flag {
  return field.least < 0 && field.most > 0;
}

auto PHOTO::SHEET::along(const Field &field, Float value) -> Float {
  if (field.most <= field.least) return 0;
  const Float most = ::last(field), back = 1 / field.bend;
  const Float held = std::min(::kept(field, value), most);
  if (!spans(field))
    return std::pow((held - field.least) / (most - field.least), back);
  const Float middle = ::zero(field);
  if (held >= 0)
    return middle + (1 - middle) * std::pow(held / most, back);
  return middle - middle * std::pow(held / field.least, back);
}

auto PHOTO::SHEET::valued(const Field &field, Float along) -> Float {
  if (field.most <= field.least) return field.least;
  const Float part = std::min(std::max(along, 0.0f), 1.0f);
  const Float run = ::last(field) - field.least;
  if (!spans(field))
    return ::rounded(field, field.least + run * std::pow(part, field.bend));
  const Float middle = ::zero(field);
  const Float value =
    part >= middle
      ? field.most * std::pow((part - middle) / (1 - middle), field.bend)
      : field.least * std::pow((middle - part) / middle, field.bend);
  return ::rounded(field, value);
}

auto PHOTO::SHEET::stepped(const Field &field, Float value, Integer turns)
  -> Float {
  const double fine = std::pow(10.0, field.places);
  return ::kept(
    field, Float((std::round(value * fine) + double(turns)) / fine));
}
