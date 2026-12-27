// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.blank.hpp"

#include <algorithm>
#include <cmath>

#include "session.values.held.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION::BLANK;

constexpr PICTURE::Colour PAPER{255, 255, 255, 255};

Blank kept;

struct Owner {
  static auto get() -> Blank { return ::kept; }
  static void set(const Blank &blank) { keep(blank); }
  static void parts(Blank &blank, auto &visit) {
    visit("width", blank.size.w, 1, PICTURE::MOST);
    visit("height", blank.size.h, 1, PICTURE::MOST);
    visit("dots", blank.dots, 1, Whole(FINEST));
    visit("ground", blank.ground, WHITE, BACK);
  }
};

const Flag filed =
  SESSION::VALUES::offer(SESSION::VALUES::parted<::Owner>("new"));

}  // namespace

auto PHOTO::SESSION::BLANK::presets() -> const Vector<Preset> & {
  static const Vector<Preset> all = {
    {"new.screen", {1920, 1080}, 72.0f},
    {"new.photo", {6000, 4000}, 300.0f},
    {"new.square", {2048, 2048}, 72.0f},
    {"new.a4", {2480, 3508}, 300.0f}};
  return all;
}

auto PHOTO::SESSION::BLANK::made(const Blank &blank, PICTURE::Colour back)
  -> PICTURE::Picture {
  PICTURE::Picture picture = PICTURE::create(blank.size);
  picture.dots = blank.dots;
  if (blank.ground == CLEAR) return picture;
  picture.layers.front().tiles =
    PICTURE::filled(blank.size, blank.ground == WHITE ? ::PAPER : back);
  return picture;
}

void PHOTO::SESSION::BLANK::keep(const Blank &blank) {
  if (!PICTURE::fits(blank.size)) return;
  ::kept = blank;
  ::kept.dots = std::clamp(std::round(blank.dots), 1.0f, FINEST);
}

void PHOTO::SESSION::BLANK::size(PICTURE::Size size) {
  keep({size, ::kept.dots, ::kept.ground});
}

auto PHOTO::SESSION::BLANK::GET::blank() -> const Blank & { return ::kept; }

auto PHOTO::SESSION::BLANK::GET::size() -> PICTURE::Size { return ::kept.size; }
