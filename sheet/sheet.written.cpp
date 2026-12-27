// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <charconv>
#include <cmath>
#include <format>

#include "sheet.steps.hpp"

namespace {
using namespace PHOTO;

constexpr Float PERCENT = 100;
constexpr Float HUNDRED = 100;
constexpr std::string_view DIGITS = "0123456789";

auto space(Char sign) -> Flag { return sign == ' ' || sign == '\t'; }

}  // namespace

auto PHOTO::SHEET::written(const Field &field, Float value) -> String {
  const Flag plain = std::abs(value) >= ::HUNDRED && value == std::round(value);
  String made = std::format("{:.{}f}", value, plain ? 0 : field.places);
  if (made.starts_with('-') && made.find_first_of("123456789") == String::npos)
    made.erase(0, 1);
  return made;
}

auto PHOTO::SHEET::read(const Field &field, const String &text)
  -> std::optional<Float> {
  String plain = text;
  std::ranges::replace(plain, ',', '.');
  plain.erase(
    0, Whole(std::ranges::find_if_not(plain, ::space) - plain.begin()));
  if (plain.starts_with('+')) plain.erase(0, 1);
  Float value = 0;
  const auto [end, failed] = std::from_chars(
    plain.data(), plain.data() + plain.size(), value, std::chars_format::fixed);
  if (failed != std::errc{} || !std::isfinite(value)) return {};
  const std::string_view unit{end, plain.data() + plain.size()};
  if (unit.find_first_of(::DIGITS) != std::string_view::npos) return {};
  if (field.full > 0 && unit.contains("px")) value *= ::PERCENT / field.full;
  return std::min(std::max(value, field.least), field.most);
}
