// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "convert.jpeg.bits.hpp"

namespace PHOTO::CONVERT::JPEG {

struct Walk {
  const Frame &frame;
  Scan scan;
  std::span<const std::uint8_t> file;
  Bits bits;
  std::array<std::int32_t, 3> last{};
  Whole ended = 0;
  Whole unit = 0;
  Flag good = true;
};

void whole(
  Walk &walk, const Table &first, const Table &rest, std::int32_t &last,
  std::int16_t *to);

void share(Walk &walk, Whole each, std::int32_t &last, std::int16_t *to);

}  // namespace PHOTO::CONVERT::JPEG
