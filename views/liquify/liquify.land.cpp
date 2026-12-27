// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "../../work.hpp"
#include "liquify.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LIQUIFY::act;
namespace NETS = LIQUIFY::NETS;

enum Answer { DISCARD, KEEP };

auto moved() -> Flag {
  if (!act().opened) return false;
  NETS::lift(act().net);
  const auto [from, to] = NETS::touched(act().net.mesh);
  return from.x < to.x && from.y < to.y;
}

auto want() -> BAKE::Want {
  const NETS::Mesh &mesh = act().net.mesh;
  return {
    .rule = nullptr,
    .gather = NETS::gather(mesh),
    .part = NETS::touched(mesh)};
}

void ask() {
  const auto said = [](STRING::Hot id) { return PHOTO::TEXT::get(id); };
  QUESTION::raise(
    LIQUIFY::NAME,
    {.text = said("liquify.question"),
     .answers = {said("liquify.discard"), said("liquify.keep")},
     .enter = ::KEEP},
    {OPTIONS::NAME, "liquify.cancel"});
}

}  // namespace

auto PHOTO::VIEWS::LIQUIFY::apply() -> Flag {
  if (act().document == 0) return false;
  if (!::moved()) return cancel();
  TRIAL::show(::want());
  TRIAL::land(PICTURE::LAID, ACT);
  clear();
  return true;
}

void PHOTO::VIEWS::LIQUIFY::settle() {
  if (act().document == 0) return;
  if (!::moved()) return static_cast<void>(cancel());
  const auto work = BAKE::begin(TRIAL::GET::before(), ::want());
  WORK::CREW::run(BAKE::parts(*work), [&](Whole part) {
    static_cast<void>(BAKE::turn(*work, part));
  });
  TRIAL::show(BAKE::done(*work));
  TRIAL::land(PICTURE::LAID, ACT);
  clear();
}

auto PHOTO::VIEWS::LIQUIFY::cancel() -> Flag {
  if (act().document == 0) return false;
  if (act().opened) static_cast<void>(TRIAL::drop());
  clear();
  return true;
}

auto PHOTO::VIEWS::LIQUIFY::leave() -> Flag {
  if (act().net.past.empty()) return cancel();
  ::ask();
  return true;
}

void PHOTO::VIEWS::LIQUIFY::answered() {
  if (QUESTION::taken(NAME) == ::DISCARD) static_cast<void>(cancel());
}
