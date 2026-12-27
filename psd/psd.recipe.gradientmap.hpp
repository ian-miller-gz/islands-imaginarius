// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "psd.rule.hpp"

namespace PHOTO::PSD::GRADIENT {

constexpr Float WAY = 4096.0f / 100.0f;
constexpr Float DEEP = 65535.0f;
constexpr Float VEIL = 255.0f / 100.0f;
constexpr Whole MIDDLE = 50;

auto placed(const Numbers &all) -> Whole;

auto made(Body body) -> Taken;

}  // namespace PHOTO::PSD::GRADIENT
