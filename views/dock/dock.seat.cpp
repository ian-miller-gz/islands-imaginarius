// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "dock.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCK = PHOTO::VIEWS::DOCK;

void seated(STRING::Hot name, Float top) {
  const GUI::Handle page = FACE::GET::page(name);
  for (Whole group = 0; group < DOCK::GROUPS; ++group) {
    const auto [x, y, w, h] = DOCK::box(group);
    const String id = std::format("{}.{}", name, group);
    GUI::set(page, id.c_str(), GUI::Visibility{h > 0.0f});
    if (h <= 0.0f) continue;
    GUI::set(page, id.c_str(), GUI::Position{0.0f, y - top});
    GUI::set(page, id.c_str(), GUI::Extent{w, h});
  }
}

}  // namespace

void PHOTO::VIEWS::DOCK::seat() {
  const auto [x, y, w, h] = ROOM::GET::plan().column;
  const GUI::Handle page = FACE::GET::page(HEADS);
  GUI::set(page, HEADS, GUI::Position{x, y});
  GUI::set(page, HEADS, GUI::Extent{w, h});
  ::seated(PAGE, y);
  ::seated(HEADS, y);
}
