// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.liquify.hpp"

#include <algorithm>
#include <utility>

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::LIQUIFY;

auto walked(Act &act, Vector<Mesh> &from, Vector<Mesh> &to) -> Flag {
  if (from.empty()) return false;
  to.push_back(std::exchange(act.mesh, std::move(from.back())));
  from.pop_back();
  return true;
}

}  // namespace

void PHOTO::TOOLS::LIQUIFY::lift(Act &act) {
  if (!std::exchange(act.pressed, false)) return;
  if (act.past.back().knots == act.mesh.knots)
    act.past.pop_back();
  else
    act.future.clear();
}

void PHOTO::TOOLS::LIQUIFY::drop(Act &act) {
  if (!std::exchange(act.pressed, false)) return;
  act.mesh = std::move(act.past.back());
  act.past.pop_back();
}

auto PHOTO::TOOLS::LIQUIFY::undo(Act &act) -> Flag {
  lift(act);
  return ::walked(act, act.past, act.future);
}

auto PHOTO::TOOLS::LIQUIFY::redo(Act &act) -> Flag {
  lift(act);
  return ::walked(act, act.future, act.past);
}

auto PHOTO::TOOLS::LIQUIFY::restore(Act &act) -> Flag {
  lift(act);
  if (std::ranges::all_of(
        act.mesh.knots, [](const Knot &one) { return one == nullptr; }))
    return false;
  act.past.push_back(std::exchange(act.mesh, mesh(act.mesh.size)));
  act.future.clear();
  return true;
}
