// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <chrono>

#include "work.acts.hpp"

namespace PHOTO::WORK::ACTS {

using Clock = std::chrono::steady_clock;

struct Acts {
  Vector<Act> waiting;
  Act standing;
  Flag stands = false;
  Clock::time_point since;
  THREADS::Shared<Float> done{0.0f};
  Desk desk{true};
};

auto held() -> Acts &;

}  // namespace PHOTO::WORK::ACTS
