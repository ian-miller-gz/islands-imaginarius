// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <utility>

#include "../../session.hpp"
#include "layers.fills.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot MENU_NAME = "layer.adjust", NUMBERS = "properties";
constexpr Whole MOST = 64;

constexpr std::pair<STRING::Hot, Whole> MENUS[] = {
  {MENU_NAME, 0}, {LAYERS::FILLS::BOTH, 100}};

auto able() -> Flag { return PIECE::GET::idle(DOCUMENTS::GET::front()); }

template <Whole AT>
void taken() {
  const Vector<const RECIPE::Row *> rows = ADJUST::listed();
  if (AT < rows.size())
    LAYERS::adjust(DOCUMENTS::GET::front(), rows[AT]->sheet.name);
}

template <Whole... AT>
constexpr auto acts(std::index_sequence<AT...>) {
  return std::array<void (*)(), sizeof...(AT)>{::taken<AT>...};
}
constexpr auto ACTS = ::acts(std::make_index_sequence<::MOST>());

void turned() {
  static Flag done = false;
  if (std::exchange(done, true)) return;
  const Vector<const RECIPE::Row *> rows = ADJUST::listed();
  for (const auto &[menu, from] : ::MENUS)
    for (Whole at = 0; at < std::min(rows.size(), ::MOST); ++at)
      static_cast<void>(MENU::offer(
        MENU::Row{
          .menu = menu,
          .id = rows[at]->sheet.title,
          .rank = from + rows[at]->rank,
          .act = ::ACTS[at],
          .able = ::able}));
}

const Flag filed = VIEWS::offer(
  Turn{.name = "layers.adjust", .stage = HEAD, .turn = ::turned});

}  // namespace

void PHOTO::VIEWS::LAYERS::adjust(Whole document, const String &recipe) {
  static_cast<void>(act(document, [document, recipe] {
    if (ADJUST::add(document, recipe)) DOCK::show(::NUMBERS);
  }));
}
