// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <string_view>

#include "../../composite.hpp"
#include "../../session.hpp"
#include "../../tools.hpp"
#include "../../views.hpp"
#include "../views.picked.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PRESS::Pull;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "form.pick";
constexpr Whole SIDE = 5;

struct Hand {
  STRING::Hot page = "";
  PICTURE::Picture given;
  PICTURE::SEARCH::Reader read;
  PICKED::Pick pick;
  Flag met = false;
};
Hand hand;

auto once(PICTURE::SEARCH::Reader read) -> PICTURE::SEARCH::Reader {
  const auto held = std::make_shared<Map<Whole, PICTURE::Tile>>();
  return [held, read = std::move(read)](Whole tile) {
    const auto [at, fresh] = held->try_emplace(tile);
    if (fresh) at->second = read(tile);
    return at->second;
  };
}

auto ready() -> Flag {
  return *PICKED::GET::asked() != '\0' && !ZOOM::GET::spaced();
}

auto wants(const Pull &pull) -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  if (!::ready() || pull.document != front) return false;
  ::hand = {.page = PICKED::GET::asked()};
  const Flag formed = std::string_view(::hand.page) == FORM::NAME;
  const Flag tried = TRIAL::GET::standing() && TRIAL::GET::document() == front;
  const PICTURE::Picture &now =
    tried ? TRIAL::GET::before() : DOCUMENTS::GET::picture(front);
  ::hand.given = formed ? now : COMPOSITE::beneath(now, now.aimed);
  ::hand.read = ::once(COMPOSITE::reader(::hand.given, !formed));
  return true;
}

auto risen(const Pull &pull) -> Float {
  const Float scale = VIEWPORTS::GET::standing(pull.region).scale;
  return ROOM::boxed({0, 0, 0, (pull.from.y - pull.to.y) * scale}).h;
}

void turned(const Pull &pull) {
  auto &[page, given, read, pick, met] = ::hand;
  if (std::string_view(page) != PICKED::GET::asked()) page = "";
  const auto colour =
    TOOLS::PICK::sampled(read, given.size, VIEWPORT::cell(pull.to), ::SIDE);
  if (colour) pick.colour = *colour;
  pick.began = colour && !met;
  met = met || colour;
  pick.up = ::risen(pull);
  pick.ended = pull.closed;
  if (met && *page != '\0') PICKED::give(page, pick);
  if (pull.closed) ::hand = {};
}

void dropped() {
  ::hand.pick.dropped = ::hand.pick.ended = true;
  if (::hand.met) PICKED::give(::hand.page, ::hand.pick);
  ::hand = {};
}

const Flag filed = PRESS::offer(
                     {.name = ::NAME,
                      .rank = PRESS::HAND,
                      .wants = ::wants,
                      .turn = ::turned,
                      .drop = ::dropped}) &&
                   OUTLINE::TIP::veil([](Whole) { return ::ready(); });

}  // namespace
