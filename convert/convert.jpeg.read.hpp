// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "convert.jpeg.internal.hpp"

namespace PHOTO::CONVERT::JPEG {

struct Segment {
  std::span<const std::uint8_t> file;
  Whole at = 0;
  auto left() const -> Whole { return file.size() - at; }
  auto rest() const -> std::span<const std::uint8_t> {
    return file.subspan(at);
  }
  auto one() -> Whole { return Whole(file[at++]); }
  auto two() -> Whole {
    const Whole high = one();
    return high << 8 | one();
  }
};

auto framed(Segment part, Flag later, Frame &frame) -> Flag;

auto scanned(Segment part, const Frame &frame, Scan &scan) -> Flag;

}  // namespace PHOTO::CONVERT::JPEG
