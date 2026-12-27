// SPDX-License-Identifier: AGPL-3.0-or-later
#include <deque>
#include <utility>

#include "work.saves.hpp"

namespace {
using namespace PHOTO;

struct Saves {
  std::deque<WORK::Job> waiting;
  WORK::Desk desk{true};
  Flag spare = false;
};

auto held() -> Saves & {
  static Saves saves;
  return saves;
}

void begun() {
  Saves &saves = ::held();
  if (WORK::GET::busy(saves.desk) || saves.waiting.empty()) return;
  saves.spare = saves.waiting.front().spare;
  WORK::ask(saves.desk, std::move(saves.waiting.front()));
  saves.waiting.pop_front();
}

}  // namespace

void PHOTO::WORK::SAVES::ask(Job job) {
  ::held().waiting.push_back(std::move(job));
}

void PHOTO::WORK::SAVES::turn() {
  ::begun();
  WORK::turn(::held().desk);
}

auto PHOTO::WORK::SAVES::share(Whole parts, const Part &part) -> Flag {
  return WORK::share(::held().desk, parts, part);
}

void PHOTO::WORK::SAVES::finish() {
  while (GET::waiting() > 0) {
    ::begun();
    WORK::settle(::held().desk);
  }
  WORK::close(::held().desk);
}

void PHOTO::WORK::SAVES::leave() {
  Saves &saves = ::held();
  std::erase_if(saves.waiting, [](const Job &job) { return job.spare; });
  if (saves.spare) static_cast<void>(WORK::halt(saves.desk));
  finish();
}

auto PHOTO::WORK::SAVES::GET::waiting() -> Whole {
  return ::held().waiting.size() + (WORK::GET::busy(::held().desk) ? 1 : 0);
}
