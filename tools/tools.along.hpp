// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../path.hpp"

namespace PHOTO::TOOLS::ALONG {

auto places(const PATH::Loop &loop, double step) -> Vector<PATH::Point>;

}  // namespace PHOTO::TOOLS::ALONG
