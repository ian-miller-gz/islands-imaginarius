// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>

#include "session.file.opening.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION::FILING;
using Clock = std::chrono::steady_clock;

struct Seen {
  Float done = 0.0f;
  Clock::time_point since;
};
Seen seen;

}  // namespace

auto PHOTO::SESSION::FILING::progress() -> Progress & {
  static Progress progress;
  return progress;
}

void PHOTO::SESSION::FILING::tell(Float done, Float next, Float seconds) {
  Progress &progress = FILING::progress();
  progress.next.store(next);
  progress.seconds.store(seconds);
  progress.done.store(done);
}

auto PHOTO::SESSION::FILING::GET::opening() -> Float {
  const Progress &progress = FILING::progress();
  const Float done = progress.done.load(), next = progress.next.load();
  const Clock::time_point now = Clock::now();
  if (done != ::seen.done) ::seen = {done, now};
  if (next <= done) return done;
  const Float passed = std::chrono::duration<Float>(now - ::seen.since).count();
  const Float whole = passed + progress.seconds.load();
  return whole <= 0.0f ? done : done + (next - done) * passed / whole;
}
