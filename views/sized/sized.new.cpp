// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sized.new.hpp"

#include <algorithm>
#include <format>
#include <utility>

#include "../../text.hpp"
#include "sized.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SIZED::MADE::wanted;

constexpr STRING::Hot WIDTH = "new.width", HEIGHT = "new.height";
constexpr STRING::Hot DOTS = "new.dots", SWAP = "new.swap";
constexpr STRING::Hot CREATE = "new.create", PIXELS = "new.pixels";
constexpr Whole NEAREST = 256;
constexpr Float MILLION = 1'000'000.0f;

auto given(GUI::Handle page, STRING::Hot id, Whole standing, Whole most)
  -> Whole {
  return Whole(
    std::clamp<Integer>(
      NUMBER::given(page, id, Integer(standing)), 1, Integer(most)));
}

void written(GUI::Handle page, STRING::Hot id, Whole number, Whole most) {
  const Whole end = std::clamp(2 * number, std::min(::NEAREST, most), most);
  NUMBER::write(page, {id, Integer(number), 1, Integer(end)});
}

void typed(GUI::Handle page) {
  auto &[size, dots, ground] = wanted();
  size.w = ::given(page, ::WIDTH, size.w, PICTURE::MOST);
  size.h = ::given(page, ::HEIGHT, size.h, PICTURE::MOST);
  dots =
    Float(::given(page, ::DOTS, Whole(dots), Whole(SESSION::BLANK::FINEST)));
  if (GUI::GET::clicked(page, ::SWAP)) std::swap(size.w, size.h);
}

void shown(GUI::Handle page) {
  const auto &[size, dots, ground] = wanted();
  ::written(page, ::WIDTH, size.w, PICTURE::MOST);
  ::written(page, ::HEIGHT, size.h, PICTURE::MOST);
  ::written(page, ::DOTS, Whole(dots), Whole(SESSION::BLANK::FINEST));
  const Flag fits = PICTURE::fits(size);
  const Float millions = Float(size.w * size.h) / ::MILLION;
  const String number = std::format("{:.{}f}", millions, millions < 1 ? 2 : 1);
  GUI::set(page, ::PIXELS, GUI::Text{PHOTO::TEXT::fill(::PIXELS, {number})});
  GUI::set(page, ::PIXELS, GUI::Style{fits ? "muted" : "refused"});
  GUI::set(page, ::CREATE, GUI::Style{fits ? "call" : "place.idle"});
}

void turned() {
  const GUI::Handle page = RAISED::GET::page();
  ::typed(page);
  const Flag named = SIZED::MADE::name(page);
  SIZED::MADE::presets(page);
  SIZED::MADE::grounds(page);
  ::shown(page);
  if (named || NUMBER::entered(page) || GUI::GET::clicked(page, ::CREATE))
    SIZED::MADE::create();
}

const Flag filed = RAISED::offer(
  {.name = SIZED::NEW,
   .panel = "new.window",
   .title = "new.title",
   .first = "new.name",
   .call = ::CREATE,
   .seat = RAISED::CANVAS,
   .opened = [] { SIZED::MADE::begin(RAISED::GET::page()); },
   .turn = ::turned,
   .leaving = SIZED::MADE::end,
   .cancel = "new.cancel"});

}  // namespace
