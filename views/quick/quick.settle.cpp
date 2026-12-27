// SPDX-License-Identifier: AGPL-3.0-or-later
#include <optional>
#include <utility>

#include "../views.selection.alpha.hpp"
#include "quick.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PHOTO::PALETTE::Colour;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace HANDS = SESSION::COLOURS;

constexpr STRING::Hot ACT = "act.quick";
constexpr STRING::Hot NOTHING = "note.unselected", FAINT = "note.faint";
constexpr PHOTO::PALETTE::Channel FULL = PHOTO::PALETTE::WHOLE;
constexpr Colour BLACK = {0, 0, 0, ::FULL};
constexpr Colour WHITE = {::FULL, ::FULL, ::FULL, ::FULL};

struct Pair {
  Colour first, second;
};
std::optional<Pair> kept;

void put(const Pair &pair) {
  HANDS::first(pair.first);
  HANDS::second(pair.second);
}

auto empty(const PICTURE::Cover &cover) -> Flag {
  for (Whole tile = 0; tile < PICTURE::tiles(cover.size); ++tile)
    if (PICTURE::shade(cover, tile)) return false;
  return true;
}

}  // namespace

void PHOTO::VIEWS::QUICK::settle(Whole document) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (!picture.selection) return;
  const PICTURE::Cover &cover = *picture.selection;
  const Flag none = ::empty(cover);
  if (none || ::empty(PICTURE::rest(cover))) {
    PICTURE::Picture after = picture;
    after.selection = nullptr;
    static_cast<void>(DOCUMENTS::apply(
      document,
      PICTURE::edit(PICTURE::SELECTED, picture, std::move(after), ::ACT)));
    if (none) FOOT::note(FOOT::TOLD, ::NOTHING);
    return;
  }
  if (SELECTION::faint(cover)) FOOT::note(FOOT::TOLD, ::FAINT);
}

auto PHOTO::VIEWS::QUICK::blank(const PICTURE::Picture &picture) -> Flag {
  return picture.face != PICTURE::QUICK && picture.selection &&
         ::empty(*picture.selection);
}

void PHOTO::VIEWS::QUICK::hands() {
  const Flag quick = GET::standing(DOCUMENTS::GET::front());
  if (quick == ::kept.has_value()) return;
  if (!quick) return ::put(*std::exchange(::kept, std::nullopt));
  ::kept = {HANDS::GET::first(), HANDS::GET::second()};
  ::put({::BLACK, ::WHITE});
}
