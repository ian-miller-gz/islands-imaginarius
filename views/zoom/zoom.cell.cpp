// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <optional>

#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot NAME = "zoom.cell", BASE = "photo", CELL = "foot.zoom";
constexpr Whole READ = 970;

constexpr Float SLACK = 4.0f;
constexpr Float DOUBLE = 100.0f;

String written;

struct Held {
  Flag stands = false, pulled = false;
  Float from = 0.0f, scale = 1.0f;
};
Held held;

auto pulled(GUI::Handle page, Float scale) -> std::optional<Float> {
  const Float at = GUI::GET::spot(page).x;
  for (const GUI::Event &event : GUI::GET::events(page))
    if (event.kind == GUI::Event::PRESSED && event.id == ::CELL)
      ::held = {true, false, at, scale};
  ::held.stands = ::held.stands && GUI::GET::held(page);
  if (!::held.stands) return std::nullopt;
  const Float across = at - ::held.from;
  ::held.pulled = ::held.pulled || std::abs(across) >= ::SLACK;
  if (!::held.pulled) return std::nullopt;
  return VIEWPORT::held(::held.scale * std::exp2(across / ::DOUBLE));
}

auto given(GUI::Handle page) -> std::optional<Float> {
  if (GUI::GET::committed(page, ::CELL)) {
    const String said = GUI::GET::text(page, ::CELL);
    return said == ::written ? std::nullopt : VIEWPORT::scaled(said);
  }
  const Flag twice = GUI::GET::dialled(page, ::CELL) && !::held.pulled;
  return twice ? std::optional(1.0f) : std::nullopt;
}

void wrote(GUI::Handle page, Float scale) {
  GUI::set(page, ::CELL, GUI::Value{std::log2(scale)});
  if (GUI::GET::seated(page) && GUI::GET::editing(page) == ::CELL) return;
  ::written = VIEWPORT::percent(scale);
  GUI::set(page, ::CELL, GUI::Text{::written});
}

void loosened(GUI::Handle page) {
  if (GUI::GET::seated(page) || GUI::GET::held(page)) return;
  if (GUI::GET::editing(page) == ::CELL) GUI::edit(page, "");
}

void turned() {
  const GUI::Handle page = FACE::GET::page(::BASE);
  const Flag stands = ZOOM::GET::able();
  GUI::set(page, ::CELL, GUI::Visibility{stands});
  if (!stands) return;
  const Whole region = SPLIT::GET::focus();
  const Float now = VIEWPORTS::GET::standing(region).scale;
  const auto pull = ::pulled(page, now), typed = ::given(page);
  if (const auto scale = pull ? pull : typed)
    if (*scale != now) VIEWPORTS::zoom(region, *scale);
  ::wrote(page, VIEWPORTS::GET::standing(region).scale);
  ::loosened(page);
}

const Flag filed = VIEWS::offer(
  Turn{.name = ::NAME, .stage = TURN, .rank = ::READ, .turn = ::turned});

}  // namespace
