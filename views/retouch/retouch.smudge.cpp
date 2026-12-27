// SPDX-License-Identifier: AGPL-3.0-or-later
#include "retouch.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TOOLS::SMUDGE::Smudge;

constexpr Float CENT = 100.0f;

auto begun(const STROKE::Press &press) -> STROKE::Engine {
  const std::shared_ptr<Smudge> smudge = TOOLS::SMUDGE::begin(
    press.picture, STROKE::tip(RETOUCH::SMUDGE),
    OWN::value(RETOUCH::SMUDGE, "strength") / ::CENT,
    OWN::value(RETOUCH::SMUDGE, "all") > 0.0f);
  return {
    .reach = [smudge](const TOOLS::STROKE::Place &at) { reach(*smudge, at); },
    .timed = [smudge](Float seconds) -> const PICTURE::Picture & {
      return TOOLS::SMUDGE::turn(*smudge, WORK::CREW::share(0.0f), seconds);
    },
    .owed = [smudge] { return TOOLS::SMUDGE::owed(*smudge); },
    .look = [](const PICTURE::Window &) {}};
}

const Flag filed = STROKE::offer(
  {.tool = RETOUCH::SMUDGE, .act = "act.smudge", .begin = ::begun});

}  // namespace
