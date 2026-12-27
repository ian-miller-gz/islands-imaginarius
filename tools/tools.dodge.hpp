// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "tools.paint.hpp"

namespace PHOTO::TOOLS::DODGE {

enum Range { SHADOWS, MIDTONES, HIGHLIGHTS };

using Curve = std::array<Float, 256>;

auto curve(Range range, Float exposure, Flag burns) -> Curve;

auto source(const Curve &curve, Flag keeps) -> Source;

auto sponge(Float flow, Flag saturates) -> Source;

}  // namespace PHOTO::TOOLS::DODGE
