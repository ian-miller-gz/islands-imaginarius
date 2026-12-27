// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../views.hpp"

namespace PHOTO::VIEWS::HANDLES {

constexpr STRING::Hot NAME = "handles";

auto pieces(const Shown &shown) -> Vector<WIRE::Piece>;

}  // namespace PHOTO::VIEWS::HANDLES
