// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../../text.hpp"
#include "brush.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot PLATE = "canvas.told", LABEL = "canvas.told.text";
constexpr STRING::Hot BOTH = "foot.tip", ALONE = "foot.tip.size";
constexpr Whole SEATED = 956;
constexpr Float SIGNS = 13.0f, PAD = 12.0f, DEEP = 24.0f, APART = 12.0f;

auto said() -> String {
  const TOOLS::STROKE::Tip tip = STROKE::GET::tip();
  const String size = std::to_string(Whole(std::llround(tip.size)));
  if (tip.hard) return PHOTO::TEXT::fill(::ALONE, {size});
  return PHOTO::TEXT::fill(
    ::BOTH, {size, std::to_string(Whole(std::llround(tip.hardness)))});
}

void seated(Whole region, const String &text) {
  const GUI::Handle page = SPLIT::GET::page(region);
  const auto ring = OUTLINE::TIP::GET::drawn(region);
  const Flag stands = SIZING::GET::rest().stands && ring;
  GUI::set(page, ::PLATE, GUI::Visibility{stands});
  if (!stands) return;
  const ROOM::Box view = ROOM::boxed(SPLIT::GET::body(region));
  const Float under = ring->at.y + ring->radius;
  const ROOM::Box at = ROOM::boxed({ring->at.x, under, 0.0f, 0.0f});
  const Float wide = ROOM::wide(text, ::SIGNS) + 2.0f * ::PAD;
  GUI::set(
    page, ::PLATE,
    GUI::Position{
      std::clamp(
        std::round(at.x - view.x - wide / 2.0f), 0.0f,
        std::max(view.w - wide, 0.0f)),
      std::clamp(
        std::round(at.y - view.y + ::APART), 0.0f,
        std::max(view.h - ::DEEP - ::APART, 0.0f))});
  GUI::set(page, ::PLATE, GUI::Extent{wide, ::DEEP});
  GUI::set(page, ::LABEL, GUI::Text{text});
}

void turned() {
  const Flag stands = SIZING::GET::rest().stands;
  const String text = stands ? ::said() : String();
  for (Whole region = 0; region < SPLIT::REGIONS; ++region)
    ::seated(region, text);
  if (stands) FOOT::say(FOOT::PULL, text);
}

const Flag filed = VIEWS::offer(
  Turn{
    .name = "brush.sizing.told",
    .stage = TURN,
    .rank = ::SEATED,
    .turn = ::turned});

}  // namespace
