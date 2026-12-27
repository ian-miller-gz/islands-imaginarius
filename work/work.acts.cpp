// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "work.acts.held.hpp"

namespace {
using namespace PHOTO;
using WORK::ACTS::Act;
using WORK::ACTS::Acts;
using WORK::ACTS::Clock;
using WORK::ACTS::held;

auto queued(Whole document) -> Vector<Act>::iterator {
  return std::ranges::find(held().waiting, document, &Act::document);
}

auto wrapped(std::function<void()> inner) -> std::function<void()> {
  return [inner = std::move(inner)] {
    held().stands = false;
    if (inner) inner();
  };
}

void begun() {
  Acts &acts = held();
  acts.standing = std::move(acts.waiting.front());
  acts.waiting.erase(acts.waiting.begin());
  acts.stands = true;
  acts.since = Clock::now();
  acts.done.store(0.0f);
  WORK::Job &job = acts.standing.job;
  WORK::ask(
    acts.desk, {std::move(job.turn), ::wrapped(std::move(job.land)),
                ::wrapped(std::move(job.drop))});
}

}  // namespace

auto PHOTO::WORK::ACTS::ask(Act act) -> Flag {
  if (GET::busy(act.document)) return false;
  held().waiting.push_back(std::move(act));
  return true;
}

auto PHOTO::WORK::ACTS::again(Act act) -> Flag {
  static_cast<void>(halt(act.document));
  held().waiting.push_back(std::move(act));
  return true;
}

auto PHOTO::WORK::ACTS::halt(Whole document) -> Flag {
  if (const auto found = ::queued(document); found != held().waiting.end()) {
    held().desk.dropped.push_back(std::move(found->job));
    held().waiting.erase(found);
    return true;
  }
  return GET::busy(document) && WORK::halt(held().desk);
}

void PHOTO::WORK::ACTS::turn() {
  WORK::turn(held().desk);
  if (held().stands || held().waiting.empty()) return;
  ::begun();
  WORK::turn(held().desk);
}

void PHOTO::WORK::ACTS::close() {
  for (Act &act : std::exchange(held().waiting, {}))
    held().desk.dropped.push_back(std::move(act.job));
  WORK::close(held().desk);
}

auto PHOTO::WORK::ACTS::GET::busy(Whole document) -> Flag {
  const Acts &acts = held();
  return (acts.stands && acts.standing.document == document) ||
         ::queued(document) != held().waiting.end();
}
