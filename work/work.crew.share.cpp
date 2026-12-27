// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>

#include "work.crew.hpp"

namespace {
using namespace PHOTO;
using Clock = std::chrono::steady_clock;

constexpr Whole FEW = 8;

void whole(const WORK::Part &part, Whole at) {
  while (!part(at)) {
  }
}

auto alone(Whole parts, const WORK::Part &part, Float seconds) -> Flag {
  const Clock::time_point since = Clock::now();
  for (Whole at = 0; at < parts; ++at) {
    const std::chrono::duration<Float> spent = Clock::now() - since;
    if (at > 0 && seconds > 0.0f && spent.count() >= seconds) return false;
    ::whole(part, at);
  }
  return true;
}

}  // namespace

auto PHOTO::WORK::CREW::share(Float seconds) -> Share {
  return [seconds](Whole parts, const Part &part) {
    if (parts <= ::FEW) return ::alone(parts, part, seconds);
    const auto each = [&](Whole at) { ::whole(part, at); };
    return run(parts, each, seconds) == parts;
  };
}
