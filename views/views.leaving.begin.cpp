// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../work.hpp"
#include "views.leaving.internal.hpp"
#include "views.liquify.hpp"
#include "views.stroke.hpp"
#include "views.transform.hpp"
#include "views.trial.hpp"
#include "views.typing.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace ACTS = PHOTO::WORK::ACTS;

auto landing() -> Flag {
  if (TYPING::GET::document() != 0 || STROKE::GET::standing()) return true;
  if (TRIAL::GET::landing()) return true;
  const auto busy = [](Whole document) { return ACTS::GET::busy(document); };
  const LEAVING::Standing &now = LEAVING::standing();
  return now.quitting ? ACTS::GET::busy()
                      : std::ranges::any_of(now.rest, busy);
}

}  // namespace

void PHOTO::VIEWS::LEAVING::settle() {
  TRANSFORM::settle();
  LIQUIFY::settle();
  TYPING::end(true);
}

void PHOTO::VIEWS::LEAVING::begin() {
  settle();
  if (::landing()) return;
  standing().due = false;
  standing().quitting ? onward() : next();
}
