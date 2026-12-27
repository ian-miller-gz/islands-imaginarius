// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "resize.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RESIZE::Standing;
using RESIZE::standing;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace FRAMES = RESAMPLE::FRAMES;

constexpr STRING::Hot LINK = "resize.linked", MARK = "resize.linked.mark";
constexpr STRING::Hot AREA = "resize.area", APPLY = "resize.apply";
constexpr STRING::Hot UNITS[] = {"resize.pixels", "resize.percent"};
constexpr STRING::Hot READINGS[] = {
  "resize.nearest", "resize.bilinear", "resize.bicubic"};

void linked(GUI::Handle page) {
  Standing &now = standing();
  if (GUI::GET::clicked(page, ::LINK)) {
    now.linked = !now.linked;
    const auto [w, h] = DOCUMENTS::GET::picture(now.document).size;
    const double high = std::round(double(now.size.w) * double(h) / double(w));
    if (now.linked) now.size.h = std::max<Whole>(1, Whole(high));
  }
  GUI::set(page, ::LINK, GUI::Style{now.linked ? "selected" : "place"});
  GUI::set(page, ::MARK, GUI::Image{now.linked ? "mark.link" : "mark.unlink"});
}

void chosen(GUI::Handle page) {
  Standing &now = standing();
  Whole unit = now.percent ? 1 : 0, reading = now.reading;
  RESIZE::choose(page, ::UNITS, unit);
  RESIZE::choose(page, ::READINGS, reading);
  now.percent = unit == 1;
  now.reading = PICTURE::Reading(reading);
}

void applied() {
  const Standing now = standing();
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(now.document);
  if (!PICTURE::fits(now.size)) return;
  RAISED::lower();
  if (now.size == picture.size)
    return FRAMING::dots(now.document, Float(now.dots));
  FRAMING::ask(
    now.document,
    FRAMES::Want{
      now.size, FRAMES::scaled(picture.size, now.size), now.reading,
      Float(now.dots)},
    "act.size");
}

void turned() {
  const Whole document = standing().document;
  if (document == 0 || document != DOCUMENTS::GET::front())
    return RAISED::lower();
  const GUI::Handle page = RAISED::GET::page();
  const Flag entered = RESIZE::entered(page);
  RESIZE::read(page);
  ::linked(page);
  ::chosen(page);
  RESIZE::write(page);
  RESIZE::note(page);
  const Flag fits = PICTURE::fits(standing().size);
  GUI::set(page, ::AREA, GUI::Text{RESIZE::weighed(standing().size)});
  GUI::set(page, ::AREA, GUI::Style{fits ? "muted" : "refused"});
  GUI::set(page, ::APPLY, GUI::Style{fits ? "call" : "place.idle"});
  if (entered || GUI::GET::clicked(page, ::APPLY)) ::applied();
}

void opened() {
  const GUI::Handle page = RAISED::GET::page();
  RESIZE::write(page);
  RESIZE::seat(page, "resize.width");
}

const Flag filed = RAISED::offer(
  {.name = RESIZE::NAME,
   .panel = "resize.window",
   .title = "resize.title",
   .first = "resize.width",
   .call = ::APPLY,
   .seat = RAISED::CANVAS,
   .lets = true,
   .opened = ::opened,
   .turn = ::turned,
   .cancel = "resize.cancel",
   .act = "Image size"});

}  // namespace

auto PHOTO::VIEWS::RESIZE::standing() -> Standing & {
  static Standing one;
  return one;
}
