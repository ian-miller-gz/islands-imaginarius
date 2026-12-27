// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "resize.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RESIZE::free;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace FRAMES = RESAMPLE::FRAMES;

constexpr STRING::Hot LIST = "image", TURNS = "image.rotate";
constexpr RAISED::Control DOOR = BAR::at("image");

auto able() -> Flag { return free() != 0; }

auto selected() -> Flag {
  return able() && DOCUMENTS::GET::picture(free()).selection;
}

void rotated() { RAISED::raise(RESIZE::TURN, ::DOOR); }

template <Integer DEGREES>
void turned() {
  const PICTURE::Size size = DOCUMENTS::GET::picture(free()).size;
  FRAMING::ask(free(), FRAMES::turned(size, DEGREES), "act.rotate");
}

template <Flag DOWN>
void flipped() {
  const PICTURE::Size size = DOCUMENTS::GET::picture(free()).size;
  FRAMING::ask(
    free(), FRAMES::flipped(size, DOWN),
    DOWN ? "act.image.down" : "act.image.across");
}

void cropped() {
  const PICTURE::Selection held = DOCUMENTS::GET::picture(free()).selection;
  FRAMING::ask(free(), PICTURE::FRAME::framed(PICTURE::box(*held)), "act.crop");
}

void trimmed() { FRAMING::trim(free()); }

const MENU::Row ROWS[] = {
  {::TURNS, "image.rotate.half", 10, ::turned<180>, ::able},
  {::TURNS, "image.rotate.right", 20, ::turned<90>, ::able},
  {::TURNS, "image.rotate.left", 30, ::turned<-90>, ::able},
  {::TURNS, "image.rotate.by", 40, ::rotated, ::able},
  {::TURNS, "image.flip.across", 110, ::flipped<false>, ::able},
  {::TURNS, "image.flip.down", 120, ::flipped<true>, ::able},
  {::LIST, "image.crop", 310, ::cropped, ::selected},
  {::LIST, "image.trim", 320, ::trimmed, ::able}};

const Flag filed = std::ranges::all_of(
  ::ROWS, [](const MENU::Row &row) { return MENU::offer(row); });

}  // namespace
