// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "layers.lines.hpp"
#include "layers.order.hand.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LAYERS::Press;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "order", LINE = "layers.drop";

LAYERS::Pull pull;

auto wants(const Press &press) -> Flag {
  return press.travelled &&
         (press.cell == LAYERS::THUMB || press.cell == LAYERS::VEIL ||
          press.cell == LAYERS::TITLE);
}

void turned(const Press &press) {
  if (::pull.document == 0) ::pull = LAYERS::pulled(press);
  const GUI::Handle page = LAYERS::GET::page();
  if (::pull.free) {
    static_cast<void>(CARRY::turn(
      {.document = page,
       .list = LAYERS::LIST,
       .line = ::LINE,
       .count = LAYERS::lines().size(),
       .copy = true,
       .closed = press.closed},
      press.from));
    LAYERS::follow(page, ::pull);
    LAYERS::pointed(page, ::pull.aim);
  }
  if (!press.closed) return;
  LAYERS::cleared(page);
  LAYERS::land(std::exchange(::pull, {}));
}

void dropped() {
  ::pull = {};
  CARRY::drop();
  LAYERS::cleared(LAYERS::GET::page());
}

void told(const DOCUMENTS::Told &told) {
  if (told.document == ::pull.document && ::pull.free)
    static_cast<void>(LAYERS::drop());
}

const Flag filed =
  LAYERS::offer(
    {.name = ::NAME, .wants = ::wants, .turn = ::turned, .drop = ::dropped}) &&
  DOCUMENTS::offer({.name = "layers.order", .told = ::told});

}  // namespace

auto PHOTO::VIEWS::LAYERS::carried() -> Carried {
  return ::pull.free ? Carried{::pull.layer, ::pull.copy} : Carried{};
}

auto PHOTO::VIEWS::LAYERS::lifted(Whole layer) -> Flag {
  return ::pull.free && !::pull.copy && ::pull.held.contains(layer);
}

auto PHOTO::VIEWS::LAYERS::door() -> String { return ::pull.aim.door; }
