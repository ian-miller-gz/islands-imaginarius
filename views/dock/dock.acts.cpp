// SPDX-License-Identifier: AGPL-3.0-or-later
#include "dock.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCK = PHOTO::VIEWS::DOCK;

auto raised() -> Flag {
  const ROOM::Kept kept = ROOM::GET::kept();
  if (kept.mode == ROOM::NORMAL && !kept.bare) return false;
  ROOM::turn(ROOM::NORMAL);
  ROOM::hide(false);
  return true;
}

}  // namespace

void PHOTO::VIEWS::DOCK::show(STRING::Hot name) {
  const Panel *one = panel(name);
  if (one == nullptr) return;
  Stand &stand = stands()[one->group];
  stand.front = one->name;
  stand.folded = false;
  reckon();
}

auto PHOTO::VIEWS::DOCK::toggle(STRING::Hot name) -> Flag {
  const Panel *one = panel(name);
  if (one == nullptr) return false;
  if (!::raised() && GET::shown(name))
    fold(one->group, true);
  else
    show(name);
  return true;
}

void PHOTO::VIEWS::DOCK::fold(Whole group, Flag folded) {
  if (group >= GROUPS) return;
  stands()[group].folded = folded;
  reckon();
}

void PHOTO::VIEWS::DOCK::reset() {
  static_cast<void>(::raised());
  stands() = first();
  forget();
  ROOM::widen(0.0f);
  reckon();
}
