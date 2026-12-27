// SPDX-License-Identifier: AGPL-3.0-or-later
#include "layers.fills.hpp"

#include <memory>
#include <utility>

#include "../../recipe.hpp"
#include "../../session.hpp"
#include "../../text.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LAYERS::FILLS::MENU;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NOTE = "note.filling", NUMBERS = "properties";
constexpr STRING::Hot SOLID = "fill.solid.title";
constexpr STRING::Hot GRADIENT = "fill.gradient.title";
constexpr Whole LIVE = 1024;
constexpr Whole FIRST = 10, SECOND = 20;

auto able() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  return front != 0 && PIECE::GET::idle(front);
}

auto ruled() -> PICTURE::Rule {
  const STRING::Hot name = RECIPE::FILLS::GRADIENT;
  SHEET::Values values = SHEET::rest(RECIPE::row(name)->sheet);
  RECIPE::STOPS::put(values, 0, RAMP::worn(RAMP::BOTH, {}));
  return RECIPE::made(name, std::move(values));
}

void landed(Whole document, PICTURE::Picture after) {
  const DOCUMENTS::Answer answer = DOCUMENTS::apply(
    document, PICTURE::edit(
                PICTURE::STACKED, DOCUMENTS::GET::picture(document),
                std::move(after), ::GRADIENT));
  if (answer == DOCUMENTS::LAID) DOCK::show(::NUMBERS);
}

void graded(Whole document) {
  const PICTURE::Picture before = DOCUMENTS::GET::picture(document);
  const Flag large = PICTURE::tiles(before.size) > ::LIVE;
  const auto made = std::make_shared<PICTURE::Picture>();
  const auto turn = [made, before, large, rule = ::ruled(),
                     title = PHOTO::TEXT::get(::GRADIENT)] {
    *made = TOOLS::COAT::added(
      before, rule, title,
      large ? WORK::Share(WORK::ACTS::share) : WORK::CREW::share(0.0f));
    return true;
  };
  static_cast<void>(MAKING::begin(
    document,
    {.note = ::NOTE, .large = large, .turn = turn, .land = [made, document] {
       ::landed(document, std::move(*made));
     }}));
}

template <void (*ACT)(Whole), Whole RANK, const STRING::Hot &TITLE>
auto filed() -> Flag {
  const auto row = [](STRING::Hot menu) {
    return MENU::Row{
      .menu = menu,
      .id = TITLE,
      .rank = RANK,
      .act = [] { ACT(DOCUMENTS::GET::front()); },
      .able = ::able};
  };
  return VIEWS::MENU::offer(row(::MENU)) &&
         VIEWS::MENU::offer(row(LAYERS::FILLS::BOTH));
}

const Flag done = ::filed<LAYERS::FILLS::solid, ::FIRST, ::SOLID>() &&
                  ::filed<LAYERS::FILLS::gradient, ::SECOND, ::GRADIENT>();

}  // namespace

void PHOTO::VIEWS::LAYERS::FILLS::gradient(Whole document) {
  if (DOCUMENTS::GET::picture(document).layers.size() >= PICTURE::LAYERS)
    return FOOT::note(FOOT::TOLD, "note.limit");
  static_cast<void>(act(document, [document] { ::graded(document); }));
}
