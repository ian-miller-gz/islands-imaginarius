// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::VIEWS::RECOVER {

enum Mode { AWAY, OFFER, LIST };

namespace GET {

auto mode() -> Mode;

auto rows() -> Vector<Whole>;

}  // namespace GET

}  // namespace PHOTO::VIEWS::RECOVER
