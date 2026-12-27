// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <tuple>

#include "views.foot.hpp"
#include "views.steps.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS::STEPS;

constexpr STRING::Hot BUSY = "note.busy";

Walk walk;

auto filed() -> Vector<Step> & {
  static Vector<Step> rows;
  return rows;
}

auto asked(auto (*act)()->Flag) -> Flag { return act != nullptr && act(); }

auto handed(const Step &step) -> Flag {
  return step.rank == PULL || step.rank == ACT;
}

}  // namespace

auto PHOTO::VIEWS::STEPS::offer(const Step &step) -> Flag {
  ::filed().push_back(step);
  std::ranges::sort(::filed(), {}, [](const Step &one) {
    return std::tuple(one.rank, std::string_view(one.name));
  });
  return true;
}

auto PHOTO::VIEWS::STEPS::offer(const Walk &walk) -> Flag {
  ::walk = walk;
  return true;
}

void PHOTO::VIEWS::STEPS::escape() {
  static_cast<void>(std::ranges::any_of(
    ::filed(), [](const Step &step) { return ::asked(step.escape); }));
}

void PHOTO::VIEWS::STEPS::enter() {
  static_cast<void>(std::ranges::any_of(
    ::filed(), [](const Step &step) { return ::asked(step.enter); }));
}

void PHOTO::VIEWS::STEPS::undo() {
  const Flag dropped = std::ranges::any_of(::filed(), [](const Step &step) {
    return ::handed(step) &&
           ::asked(step.undo == nullptr ? step.escape : step.undo);
  });
  if (!dropped) static_cast<void>(::asked(::walk.undo));
}

void PHOTO::VIEWS::STEPS::redo() {
  const Flag made = std::ranges::any_of(::filed(), [](const Step &step) {
    return ::handed(step) && ::asked(step.redo);
  });
  if (!made && !GET::standing()) static_cast<void>(::asked(::walk.redo));
}

auto PHOTO::VIEWS::STEPS::walk(Whole done) -> Flag {
  if (!GET::standing()) return ::walk.to != nullptr && ::walk.to(done);
  FOOT::note(FOOT::TOLD, ::BUSY);
  return false;
}

auto PHOTO::VIEWS::STEPS::GET::standing() -> Flag {
  return std::ranges::any_of(::filed(), [](const Step &step) {
    return ::handed(step) && ::asked(step.stands);
  });
}

auto PHOTO::VIEWS::STEPS::GET::ending() -> Flag {
  return standing() && std::ranges::all_of(::filed(), [](const Step &step) {
    return step.ends || !::handed(step) || !::asked(step.stands);
  });
}

auto PHOTO::VIEWS::STEPS::GET::undoable() -> Flag {
  if (!standing()) return ::asked(::walk.undoable);
  return std::ranges::any_of(::filed(), [](const Step &step) {
    return ::handed(step) && ::asked(step.stands) &&
           (step.undoable == nullptr || step.undoable());
  });
}

auto PHOTO::VIEWS::STEPS::GET::redoable() -> Flag {
  if (!standing()) return ::asked(::walk.redoable);
  return std::ranges::any_of(::filed(), [](const Step &step) {
    return ::handed(step) && step.redo != nullptr && ::asked(step.stands) &&
           (step.redoable == nullptr || step.redoable());
  });
}
