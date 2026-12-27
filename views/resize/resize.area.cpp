// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../text.hpp"
#include "resize.hpp"

namespace {

constexpr double MILLION = 1e6, MEGABYTE = 1048576;

auto said(double value) -> String {
  return value < 0.1 ? std::format("{:.3f}", value)
                     : std::format("{:.1f}", value);
}

}  // namespace

auto PHOTO::VIEWS::RESIZE::weighed(PICTURE::Size size) -> String {
  const double area = double(size.w) * double(size.h);
  const double room = area * sizeof(PICTURE::Colour) / ::MEGABYTE;
  return PHOTO::TEXT::fill(
    "resize.area", {::said(area / ::MILLION), ::said(room)});
}
