// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cstdint>

#include <common.hpp>

namespace PHOTO::RECIPE {

constexpr auto hash(std::uint32_t x, std::uint32_t y, std::uint32_t seed)
  -> std::uint32_t {
  std::uint32_t mix = x * 0x8da6b343u ^ y * 0xd8163841u ^ seed * 0xcb1ab31fu;
  mix = (mix ^ mix >> 15) * 0x2c1b3c6du;
  mix = (mix ^ mix >> 12) * 0x297a2d39u;
  return mix ^ mix >> 15;
}

constexpr auto chance(std::uint32_t x, std::uint32_t y, std::uint32_t seed)
  -> Float {
  return Float(hash(x, y, seed) >> 8) / 16777216.0f;
}

}  // namespace PHOTO::RECIPE
