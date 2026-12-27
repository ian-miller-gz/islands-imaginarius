// SPDX-License-Identifier: AGPL-3.0-or-later
#include "crop.hpp"

#include <string_view>
#include <utility>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VIEWS::CROP::act;
using VIEWS::CROP::choice;
using VIEWS::CROP::Crop;
namespace CROPS = TOOLS::CROP;
namespace DOCUMENTS = SESSION::DOCUMENTS;

auto held() -> Flag {
  return std::string_view(ROSTER::GET::hand().name) == VIEWS::CROP::NAME;
}

auto rested(PICTURE::Size size) -> Crop {
  const Crop whole = CROPS::whole(size);
  const double ratio = VIEWS::CROP::ratio(choice().shape, size);
  if (ratio <= 0) return whole;
  const Crop made = CROPS::shaped(whole, ratio, size);
  const Flag same = whole.w - made.w <= 1 && whole.h - made.h <= 1;
  return same ? whole : made;
}

void begun(Whole document, Flag taken) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  Crop crop = ::rested(picture.size);
  if (taken && picture.selection) {
    const auto [x, y, w, h] =
      PICTURE::FRAME::framed(PICTURE::box(*picture.selection));
    crop = {
      {double(x) + double(w) / 2, double(y) + double(h) / 2},
      double(w),
      double(h),
      0};
    choice().shape = {};
  }
  const VIEWS::CROP::Stand start{crop, choice().shape, crop.middle};
  act() = {
    .document = document, .size = picture.size, .start = start, .now = start};
}

void told(const DOCUMENTS::Told &told) {
  if (told.edit.kind == PICTURE::FRAMED && told.document == act().document)
    act().size = {};
}

const Flag filed =
  DOCUMENTS::offer({.name = VIEWS::CROP::NAME, .told = ::told});

}  // namespace

auto PHOTO::VIEWS::CROP::act() -> Act & {
  static Act one;
  return one;
}

auto PHOTO::VIEWS::CROP::choice() -> Choice & {
  static Choice one;
  return one;
}

void PHOTO::VIEWS::CROP::turn() {
  const Whole front = ::held() ? DOCUMENTS::GET::front() : 0;
  if (front == 0) act() = {};
  if (::held()) dress();
  if (front == 0) return;
  const Flag taken = act().document != front;
  if (taken || act().size != DOCUMENTS::GET::picture(front).size) {
    if (std::string_view(PRESS::GET::taker()) == NAME)
      static_cast<void>(PRESS::drop());
    if (!taken && act().fitted) VIEWPORTS::fit(front);
    ::begun(front, taken);
  }
  act().fitted = VIEWPORTS::GET::standing(SPLIT::GET::focus()).fitted;
  show();
}

auto PHOTO::VIEWS::CROP::GET::document() -> Whole { return act().document; }

auto PHOTO::VIEWS::CROP::GET::crop() -> const Crop & { return act().now.crop; }

auto PHOTO::VIEWS::CROP::GET::cuts() -> Flag {
  return act().document != 0 && crop() != CROPS::whole(act().size);
}
