// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <utility>

#include "../../session.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Facts;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace STACK = PICTURE::STACK;
namespace HOLD = LAYERS::HOLD;

constexpr STRING::Hot STILL = "layers.still";

VALUES::Standing standing;

struct Pull {
  Whole document = 0;
  Flag fill = false, carried = false;
};
Pull pull;

auto sheet() -> const SHEET::Sheet & {
  static const SHEET::Sheet two = {
    LAYERS::PAGE,
    "",
    {{.id = "opacity", .resting = Float(STACK::FULL)},
     {.id = "fill", .resting = Float(STACK::FULL)}}};
  return two;
}

auto faded(Whole percent, Flag fill) -> LAYERS::Changer {
  return [percent, fill](Facts &facts) {
    (fill ? facts.fill : facts.opacity) = STACK::kept(percent);
  };
}

void pulled(Whole document, Whole percent, Flag fill) {
  if (::pull.document == 0) ::pull = {document, fill, HOLD::take(document)};
  if (!::pull.carried) return;
  HOLD::show(
    LAYERS::altered(
      DOCUMENTS::GET::picture(document), ::faded(percent, ::pull.fill)));
}

void given(Whole document, Whole percent, Flag fill) {
  if (::pull.document == 0) return LAYERS::fade(document, percent, fill);
  ::pulled(document, percent, fill);
  if (std::exchange(::pull, {}).carried) HOLD::land();
}

void left(Whole front) {
  if (::pull.carried && ::pull.document != front)
    static_cast<void>(HOLD::drop());
  ::pull.carried = ::pull.carried && HOLD::stands();
}

void stilled(GUI::Handle page) {
  const std::string_view open = GUI::GET::editing(page);
  const Flag typed = open == LAYERS::OPACITY || open == LAYERS::FILL;
  GUI::set(page, ::STILL, GUI::Visibility{typed});
}

}  // namespace

void PHOTO::VIEWS::LAYERS::fade(Whole document, Whole percent, Flag fill) {
  const Whole held = std::min(percent, STACK::FULL);
  static_cast<void>(edit(document, [held, fill](const auto &picture) {
    return STACK::changed(picture, altered(picture, ::faded(held, fill)));
  }));
}

void PHOTO::VIEWS::LAYERS::opacity() {
  const Whole front = DOCUMENTS::GET::front();
  ::left(front);
  const Facts &facts = PICTURE::layer(shown(), aimed(shown())).facts;
  const SHEET::Values before = {
    Float(STACK::percent(facts.opacity)), Float(STACK::percent(facts.fill))};
  ::standing.values = before;
  const VALUES::Told told = VALUES::turn(PAGE, ::sheet(), ::standing);
  const Flag fill =
    ::pull.document != 0 ? ::pull.fill : ::standing.values[1] != before[1];
  const Whole now = Whole(::standing.values[fill ? 1 : 0]);
  if (front != 0 && told == VALUES::PULLED) ::pulled(front, now, fill);
  if (front != 0 && told == VALUES::SET) ::given(front, now, fill);
  if (!GUI::GET::held(GET::page())) ::pull = {};
  if (named() == 0) VALUES::loosen(PAGE, ::sheet());
  ::stilled(GET::page());
}
