// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "../../recipe.hpp"
#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using MENU::Row;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot SHADOW = "style.shadow", INNER = "style.inner";
constexpr STRING::Hot GLOW = "style.glow", STROKE = "style.stroke";
constexpr STRING::Hot OVERLAY = "style.overlay";

struct Raiser {
  String page = "photo", id = "bar.layer";
};
Raiser raiser;

void followed() {
  const std::string_view name = STYLE::MENU;
  if (MENU::GET::standing() != name && MENU::GET::second() != name) return;
  const auto [page, id] = MENU::GET::raiser();
  ::raiser = {page, id};
}

auto aimed() -> const PICTURE::Layer & {
  const PICTURE::Picture &picture =
    DOCUMENTS::GET::picture(DOCUMENTS::GET::front());
  return PICTURE::layer(picture, picture.aimed);
}

auto idle() -> Flag { return PIECE::GET::idle(DOCUMENTS::GET::front()); }

auto able() -> Flag { return ::idle() && STYLE::GET::able(::aimed()); }

auto styled() -> Flag { return ::able() && !::aimed().effects.empty(); }

auto pastes() -> Flag { return ::able() && STYLE::GET::copied(); }

template <const STRING::Hot &EFFECT>
void raised() {
  STYLE::raise(EFFECT, {::raiser.page.c_str(), ::raiser.id.c_str()});
}

template <const STRING::Hot &EFFECT>
auto shown() -> Flag {
  if (DOCUMENTS::GET::front() == 0) return false;
  const PICTURE::Rule rule = RECIPE::STYLE::found(::aimed().effects, EFFECT);
  return rule && RECIPE::STYLE::shown(*rule);
}

template <const STRING::Hot &EFFECT>
auto row(STRING::Hot title, Whole rank) -> Row {
  return {STYLE::MENU, title, rank, ::raised<EFFECT>, ::able, ::shown<EFFECT>};
}

const Flag filed =
  MENU::offer(::row<::SHADOW>("style.shadow.title", 10)) &&
  MENU::offer(::row<::INNER>("style.inner.title", 20)) &&
  MENU::offer(::row<::GLOW>("style.glow.title", 30)) &&
  MENU::offer(::row<::STROKE>("style.stroke.title", 40)) &&
  MENU::offer(::row<::OVERLAY>("style.overlay.title", 50)) &&
  MENU::offer({STYLE::MENU, "style.copy", 110, STYLE::copy, ::styled}) &&
  MENU::offer({STYLE::MENU, "style.paste", 120, STYLE::paste, ::pastes}) &&
  MENU::offer({STYLE::MENU, "style.clear", 130, STYLE::clear, ::styled}) &&
  VIEWS::offer(Turn{.name = "style.menu", .stage = HEAD, .turn = ::followed});

}  // namespace
