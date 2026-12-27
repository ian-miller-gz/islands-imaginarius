// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <string_view>

#include "../tools.hpp"
#include "views.pick.hpp"
#include "views.roster.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

PICK::Choice chosen;
constexpr Whole SIDES[] = {1, 3, 5, 11, 31};

enum Place { SAMPLE, LAYERS };

auto place(Whole side) -> Whole {
  const auto at = std::ranges::find(::SIDES, side);
  return at == std::end(::SIDES) ? 0 : Whole(at - std::begin(::SIDES));
}

}  // namespace

void PHOTO::VIEWS::PICK::choose(const Choice &choice) {
  ::chosen = {::SIDES[::place(choice.sample)], choice.aimed};
}

auto PHOTO::VIEWS::PICK::options() -> const SHEET::Sheet & {
  static const SHEET::Sheet sheet{
    .name = NAME,
    .title = "tool.pick",
    .fields = {
      {.id = "sample",
       .kind = SHEET::CHOICE,
       .words = {"point", "3", "5", "11", "31"}},
      {.id = "layers", .kind = SHEET::CHOICE, .words = {"all", "current"}}}};
  return sheet;
}

void PHOTO::VIEWS::PICK::set(const SHEET::Values &values) {
  choose({::SIDES[Whole(values[::SAMPLE])], values[::LAYERS] > 0.0f});
}

auto PHOTO::VIEWS::PICK::GET::choice() -> const Choice & { return ::chosen; }

auto PHOTO::VIEWS::PICK::GET::values() -> SHEET::Values {
  return {Float(::place(::chosen.sample)), ::chosen.aimed ? 1.0f : 0.0f};
}

auto PHOTO::VIEWS::PICK::GET::picks(Flag alt) -> Flag {
  const ROSTER::Tool &hand = ROSTER::GET::hand();
  return TOOLS::PICK::picks(
    std::string_view(hand.name) == NAME, alt, hand.picks);
}
