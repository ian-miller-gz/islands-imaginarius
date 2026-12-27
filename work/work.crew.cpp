// SPDX-License-Identifier: AGPL-3.0-or-later
#include "work.crew.hpp"

#include <algorithm>
#include <chrono>

#include "work.worker.hpp"

namespace {
using namespace PHOTO;
using Clock = std::chrono::steady_clock;

auto held() -> WORK::Desk & {
  static WORK::Desk desk{true};
  return desk;
}

auto passed(Clock::time_point since, Float seconds) -> Flag {
  const std::chrono::duration<Float> spent = Clock::now() - since;
  return seconds > 0.0f && spent.count() >= seconds;
}

}  // namespace

auto PHOTO::WORK::CREW::run(
  Whole parts, const std::function<void(Whole part)> &part, Float seconds)
  -> Whole {
  if (parts == 0) return 0;
  const Clock::time_point since = Clock::now();
  THREADS::Shared<Whole> next{0};
  together(::held(), parts - 1, [&] {
    while (next.load() == 0 || !::passed(since, seconds)) {
      const Whole at = next++;
      if (at >= parts) return;
      part(at);
    }
  });
  return std::min(next.load(), parts);
}

void PHOTO::WORK::CREW::close() { WORK::close(::held()); }
