// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.cells.hpp"
#include "../views.options.hpp"
#include "marquee.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Whole AFTER = 112;
constexpr STRING::Hot SIDES[] = {".width", ".height"};

void dressed() {
  const STRING::Hot tool = ROSTER::GET::hand().name;
  if (!MARQUEE::boxed(tool)) return;
  const GUI::Handle page = FACE::GET::page(OPTIONS::NAME);
  if (GUI::GET::extent(page, (String(tool) + ".width").c_str()).w <= 0) return;
  const Flag idle =
    MARQUEE::choice(tool).rule.style == TOOLS::SELECT::NORMAL;
  for (const STRING::Hot side : ::SIDES)
    CELLS::dim(page, (String(tool) + side).c_str(), idle);
}

const Flag filed = VIEWS::offer(
  Turn{
    .name = "marquee.dress",
    .stage = TURN,
    .rank = ::AFTER,
    .turn = ::dressed});

}  // namespace
