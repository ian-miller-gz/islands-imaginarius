// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../work.hpp"
#include "posed.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using POSED::state;
using POSED::View;

WORK::Desk desk{true};

struct Making {
  std::shared_ptr<TOOLS::POSE::Held> held;
  TOOLS::POSE::Lie lie;
  Whole region = 0;
  View view;
  PICTURE::Picture made;
};
std::shared_ptr<Making> making;

auto turned(Making &one) -> Flag {
  Flag whole = true;
  one.made = TOOLS::POSE::laid(
    *one.held, one.lie, one.view.level, &one.view.window,
    [&whole](Whole parts, const WORK::Part &part) {
      whole = WORK::share(::desk, parts, part) && whole;
      return whole;
    });
  return whole;
}

void landed() {
  const std::shared_ptr<Making> one = std::exchange(::making, nullptr);
  if (!one || state().held != one->held || state().asked != one->view.asked)
    return;
  state().views[one->region] = one->view;
  static_cast<void>(
    SURFACE::show(state().document, POSED::NAME, one->region, one->made));
}

const Flag filed = VIEWS::offer(
  Turn{.name = POSED::NAME, .stage = HEAD, .turn = [] { WORK::turn(::desk); }});

}  // namespace

void PHOTO::VIEWS::POSED::make(Whole region, const View &view) {
  ::making =
    std::make_shared<Making>(Making{state().held, lying(), region, view, {}});
  WORK::ask(
    ::desk, {.turn = [one = ::making] { return ::turned(*one); },
             .land = ::landed,
             .drop = [] { ::making = nullptr; }});
  WORK::turn(::desk);
}

auto PHOTO::VIEWS::POSED::busy() -> Flag {
  if (!WORK::GET::busy(::desk)) return false;
  const Flag stale = !::making || state().held != ::making->held ||
                     state().asked != ::making->view.asked;
  if (stale) static_cast<void>(WORK::halt(::desk));
  return true;
}

void PHOTO::VIEWS::POSED::close() {
  static_cast<void>(drop());
  WORK::close(::desk);
}
