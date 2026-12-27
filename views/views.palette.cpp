// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.palette.hpp"

#include <algorithm>
#include <string_view>
#include <utility>

#include "../session.hpp"
#include "views.face.hpp"
#include "views.palette.cell.hpp"

namespace {
using namespace PHOTO;
using VIEWS::PALETTE::Place;
using VIEWS::PALETTE::Taker;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace COLOURS = SESSION::COLOURS::GET;

constexpr STRING::Hot NAME = "palette";

struct Marked {
  Whole first = NONE, second = NONE;
};
Map<Whole, Marked> marked;

auto hint(Whole document, Place hand) -> Whole & {
  Marked &marks = ::marked[document];
  return hand == VIEWS::PALETTE::SECOND ? marks.second : marks.first;
}

auto filed() -> Vector<Taker> & {
  static Vector<Taker> rows;
  return rows;
}

const Flag heard = DOCUMENTS::offer({
  .name = ::NAME,
  .closed = [](Whole document) { ::marked.erase(document); },
});

}  // namespace

auto PHOTO::VIEWS::PALETTE::offer(const Taker &taker) -> Flag {
  const auto named = [](const Taker &one) {
    return std::string_view(one.name);
  };
  Vector<Taker> &rows = ::filed();
  rows.insert(std::ranges::upper_bound(rows, named(taker), {}, named), taker);
  return true;
}

void PHOTO::VIEWS::PALETTE::press(const Press &press) {
  static_cast<void>(std::ranges::any_of(
    ::filed(), [&](const Taker &one) { return one.take(press); }));
}

auto PHOTO::VIEWS::PALETTE::take(
  Whole document, const PHOTO::PALETTE::Palette &palette) -> Flag {
  if (!DOCUMENTS::GET::stands(document)) return false;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  PICTURE::Picture after = picture;
  after.palette = palette;
  return DOCUMENTS::apply(
           document,
           PICTURE::edit(PICTURE::SWATCHED, picture, std::move(after))) ==
         DOCUMENTS::LAID;
}

void PHOTO::VIEWS::PALETTE::aim(Whole document, Whole swatch, Place hand) {
  if (DOCUMENTS::GET::stands(document)) ::hint(document, hand) = swatch;
}

auto PHOTO::VIEWS::PALETTE::GET::page() -> GUI::Handle {
  return FACE::GET::page(PAGE);
}

auto PHOTO::VIEWS::PALETTE::GET::aimed(Whole document, Place hand) -> Whole {
  if (!DOCUMENTS::GET::stands(document)) return NONE;
  return PHOTO::PALETTE::found(
    DOCUMENTS::GET::picture(document).palette,
    hand == SECOND ? ::COLOURS::second() : ::COLOURS::first(),
    ::hint(document, hand));
}

auto PHOTO::VIEWS::PALETTE::GET::gap(Whole document) -> Whole {
  const Whole count = DOCUMENTS::GET::picture(document).palette.swatches.size();
  const Whole now = aimed(document);
  const Whole last = now == NONE ? ::hint(document, FIRST) : now;
  return last < count ? last + 1 : count;
}

auto PHOTO::VIEWS::PALETTE::GET::taken() -> Flag { return !::filed().empty(); }
