// SPDX-License-Identifier: AGPL-3.0-or-later
#include "move.hpp"

#include <format>
#include <string_view>

#include "../../session.hpp"
#include "../../text.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot GONE = "move.gone", OUTLINE = "act.select.move";
constexpr Whole SAID = 955;

void said() {
  const Flag ours = POSED::GET::standing() && !ROSTER::GET::lent();
  if (!ours || !POSED::GET::moves()) return;
  const auto [x, y] = POSED::GET::by();
  FOOT::say(
    FOOT::PULL, PHOTO::TEXT::fill(
                  ::GONE, {std::format("{:+}", x), std::format("{:+}", y)}));
}

const Flag filed =
  ROSTER::offer(
    ROSTER::Tool{
      .name = MOVE::NAME,
      .key = {.area = "Tools", .act = "Move", .chord = {.code = Whole('V')}},
      .slot = 0,
      .options = &MOVE::options(),
      .got = MOVE::values,
      .set = MOVE::set,
      .act = MOVE::press}) &&
  VIEWS::offer(
    Turn{.name = "move.said", .stage = TURN, .rank = ::SAID, .turn = ::said});

}  // namespace

auto PHOTO::VIEWS::MOVE::choice() -> Choice& {
  static Choice one;
  return one;
}

auto PHOTO::VIEWS::MOVE::handed() -> Flag {
  return std::string_view(ROSTER::GET::hand().name) == NAME;
}

auto PHOTO::VIEWS::MOVE::walled(Whole document, PICTURE::Cell by)
  -> PICTURE::Cell {
  if (!POSED::GET::ready()) return by;
  return TOOLS::MOVE::walled(
    by, POSED::GET::held().box, DOCUMENTS::GET::picture(document).size);
}

auto PHOTO::VIEWS::MOVE::act(STRING::Hot moved) -> String {
  const Flag outline =
    POSED::GET::ready() && POSED::GET::held().taking == TOOLS::POSE::OUTLINE;
  return outline ? ::OUTLINE : moved;
}
