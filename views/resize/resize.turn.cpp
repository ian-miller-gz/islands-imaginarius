// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include "resize.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace FRAMES = RESAMPLE::FRAMES;

constexpr STRING::Hot CELL = "rotate.angle", BAR = "rotate.angle.bar";
constexpr STRING::Hot SIZE = "rotate.size", APPLY = "rotate.apply";
constexpr double HALF = 180, WHOLE = 360, TENTHS = 10;

double angle = 0;

auto held(double degrees) -> double {
  const double tenths = std::round(degrees * ::TENTHS) / ::TENTHS;
  if (std::abs(tenths) <= ::HALF) return tenths;
  return std::remainder(tenths, ::WHOLE);
}

void typed(GUI::Handle page) {
  if (RESIZE::typed(page, ::CELL))
    ::angle = ::held(
      double(STRING::number<Float>(
        STRING::trim(String(GUI::GET::text(page, ::CELL))), Float(::angle))));
  for (const STRING::Hot id : {::CELL, ::BAR})
    if (GUI::GET::dialled(page, id))
      ::angle = ::held(double(GUI::GET::value(page, id)));
}

void shown(GUI::Handle page) {
  for (const STRING::Hot id : {::CELL, ::BAR})
    GUI::set(page, id, GUI::Value{Float(::angle)});
  if (!GUI::GET::seated(page) || GUI::GET::editing(page) != ::CELL)
    GUI::set(page, ::CELL, GUI::Text{std::format("{:.1f}°", ::angle)});
}

void outlined(Whole document, PICTURE::Size size) {
  const PICTURE::Spot middle{double(size.w) / 2, double(size.h) / 2};
  const PICTURE::Matrix lie = RESAMPLE::about(RESAMPLE::turn(::angle), middle);
  HANDLES::Shown shown{{RESAMPLE::corners(lie, PICTURE::window(size)), middle}};
  shown.knobs = false;
  if (::angle != 0) HANDLES::show(document, shown);
}

void applied(Whole document) {
  const FRAMES::Want want =
    FRAMES::turned(DOCUMENTS::GET::picture(document).size, ::angle);
  RAISED::lower();
  if (::angle != 0) FRAMING::ask(document, want, "act.rotate");
}

void turned() {
  const Whole document = RESIZE::free();
  if (document == 0) return RAISED::lower();
  const GUI::Handle page = RAISED::GET::page();
  const Flag entered = RESIZE::entered(page);
  ::typed(page);
  ::shown(page);
  RESIZE::note(page);
  const PICTURE::Size old = DOCUMENTS::GET::picture(document).size;
  const PICTURE::Size size = FRAMES::turned(old, ::angle).size;
  ::outlined(document, old);
  const Flag fits = PICTURE::fits(size);
  GUI::set(page, ::SIZE, GUI::Text{std::format("{} x {}", size.w, size.h)});
  GUI::set(page, ::SIZE, GUI::Style{fits ? "muted" : "refused"});
  GUI::set(page, ::APPLY, GUI::Style{fits ? "call" : "place.idle"});
  if (fits && (entered || GUI::GET::clicked(page, ::APPLY)))
    ::applied(document);
}

void opened() {
  const GUI::Handle page = RAISED::GET::page();
  ::shown(page);
  RESIZE::seat(page, ::CELL);
}

const Flag filed = RAISED::offer(
  {.name = RESIZE::TURN,
   .panel = "rotate.window",
   .title = "rotate.title",
   .first = ::CELL,
   .call = ::APPLY,
   .seat = RAISED::CANVAS,
   .opened = ::opened,
   .turn = ::turned,
   .cancel = "rotate.cancel"});

}  // namespace
