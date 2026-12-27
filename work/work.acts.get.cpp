// SPDX-License-Identifier: AGPL-3.0-or-later
#include "work.acts.held.hpp"

namespace {
constexpr std::chrono::milliseconds PATIENCE{250};
}  // namespace

auto PHOTO::WORK::ACTS::held() -> Acts & {
  static Acts acts;
  return acts;
}

auto PHOTO::WORK::ACTS::share(Whole parts, const Part &part) -> Flag {
  return WORK::share(held().desk, parts, part);
}

void PHOTO::WORK::ACTS::tell(Float done) { held().done.store(done); }

auto PHOTO::WORK::ACTS::GET::done() -> Float {
  return held().stands ? held().done.load() : 0.0f;
}

auto PHOTO::WORK::ACTS::GET::busy() -> Flag {
  return held().stands || !held().waiting.empty();
}

auto PHOTO::WORK::ACTS::GET::note() -> STRING::Hot {
  if (!held().stands || Clock::now() - held().since < ::PATIENCE) return "";
  return held().standing.note;
}
