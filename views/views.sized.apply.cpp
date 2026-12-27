// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../session.hpp"
#include "../work.hpp"
#include "views.foot.hpp"
#include "views.frame.hpp"
#include "views.sized.internal.hpp"
#include "views.steps.hpp"

namespace {

using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot LARGE = "note.over";

using WORK::ACTS::GET::busy;

Whole waited = 0;

void turned() {
  SIZED::Asked &now = SIZED::asked();
  if (now.document == 0) return;
  ++::waited;
  if (now.work) return;
  if (!DOCUMENTS::GET::stands(now.document)) return void(now = {});
  if (DOCUMENTS::ready(now.document) && !busy(now.document)) SIZED::begin();
}

const Flag filed =
  VIEWS::offer(Turn{.name = "sized.apply", .stage = TURN, .turn = ::turned}) &&
  STEPS::offer(
    STEPS::Step{
      .name = SIZED::NAME,
      .rank = STEPS::ACT,
      .escape = SIZED::withdraw,
      .stands = SIZED::GET::working,
      .ends = true});

}  // namespace

auto PHOTO::VIEWS::SIZED::asked() -> Asked & {
  static Asked one;
  return one;
}

void PHOTO::VIEWS::SIZED::apply() {
  if (GET::working()) return;
  const Whole document = GET::document();
  if (GET::frame() == GET::whole(document)) return lower();
  if (!PICTURE::fits({GET::frame().w, GET::frame().h}))
    return FOOT::note(FOOT::TOLD, ::LARGE);
  asked() = {document, GET::frame(), nullptr};
  ::waited = 0;
}

auto PHOTO::VIEWS::SIZED::withdraw() -> Flag {
  if (!GET::working()) return false;
  const auto [document, frame, work] = std::exchange(asked(), {});
  if (work) static_cast<void>(WORK::ACTS::halt(document));
  return true;
}

auto PHOTO::VIEWS::SIZED::GET::working() -> Flag {
  return asked().document != 0;
}

auto PHOTO::VIEWS::SIZED::GET::waited() -> Whole { return ::waited; }
