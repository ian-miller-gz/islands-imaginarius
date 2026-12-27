// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <format>

#include "viewport.written.hpp"

namespace {
using namespace PHOTO::VIEWPORT;

constexpr STRING::Hot FIT = "fit", GROWN = "grown", TENTHS = ".0";
constexpr Char BETWEEN = ' ', OVER = '/', SIGN = '%';
constexpr Float HUNDRED = 100.0f, LONG = 1000.0f;

auto number(String text) -> Float {
  for (Char &sign : text)
    if (sign == ',') sign = '.';
  const Float value = STRING::number<Float>(STRING::trim(text), NAN);
  return value > 0.0f && std::isfinite(value) ? value : NAN;
}

}  // namespace

auto PHOTO::VIEWPORT::written(const Stand &stand) -> String {
  if (stand.fitted) return stand.grown ? ::GROWN : ::FIT;
  return std::format(
    "{:.6g}{}{}", stand.scale, ::BETWEEN, written(stand.middle));
}

auto PHOTO::VIEWPORT::stood(const String &text) -> std::optional<Stand> {
  if (text == ::FIT) return Stand{};
  if (text == ::GROWN) return Stand{.grown = true};
  const Whole end = text.find(::BETWEEN);
  if (end == String::npos) return std::nullopt;
  const Float scale = ::number(text.substr(0, end));
  const auto middle = read(text.substr(end + 1));
  if (std::isnan(scale) || !middle) return std::nullopt;
  return Stand{held(scale), *middle, false};
}

auto PHOTO::VIEWPORT::percent(Float scale) -> String {
  const Float hundredths = held(scale) * ::HUNDRED;
  String text = std::format("{:.{}f}", hundredths, hundredths < ::LONG ? 1 : 0);
  if (text.ends_with(::TENTHS)) text.resize(text.size() - 2);
  return text + ::BETWEEN + ::SIGN;
}

auto PHOTO::VIEWPORT::scaled(const String &text) -> std::optional<Float> {
  const String said = text.substr(0, text.find(::SIGN));
  const Whole over = said.find(::OVER);
  const Float up = ::number(said.substr(0, over));
  const Float scale = over == String::npos
                        ? up / ::HUNDRED
                        : up / ::number(said.substr(over + 1));
  if (std::isnan(scale)) return std::nullopt;
  return held(scale);
}
