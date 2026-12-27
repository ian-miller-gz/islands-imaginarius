// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "work.hpp"

namespace PHOTO::WORK::CREW {

auto run(
  Whole parts, const std::function<void(Whole part)> &part,
  Float seconds = 0.0f) -> Whole;

auto share(Float seconds) -> Share;

void close();

}  // namespace PHOTO::WORK::CREW
