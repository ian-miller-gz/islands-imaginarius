// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "marquee.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SESSION::VALUES::parted;

template <const STRING::Hot &TOOL>
struct Kept {
  static auto get() -> MARQUEE::Choice { return MARQUEE::choice(TOOL); }
  static void set(const MARQUEE::Choice &one) { MARQUEE::choice(TOOL) = one; }
  static void parts(MARQUEE::Choice &one, auto &visit) {
    visit("feather", one.feather, 0, 1000);
    visit("smooth", one.smooth, 0, 1);
    visit("style", one.rule.style, 0, TOOLS::SELECT::FIXED);
    visit("wide", one.rule.wide, 1, PICTURE::MOST);
    visit("high", one.rule.high, 1, PICTURE::MOST);
  }
};

struct Joined {
  static auto get() -> SELECTION::Join { return SELECTION::GET::join(); }
  static void set(SELECTION::Join join) { SELECTION::choose(join); }
  static void parts(SELECTION::Join &join, auto &visit) {
    visit("join", join, TOOLS::SELECT::NEW, TOOLS::SELECT::INTERSECT);
  }
};

const Flag filed =
  SESSION::VALUES::offer(parted<::Kept<MARQUEE::BOX>>("tool.marquee")) &&
  SESSION::VALUES::offer(parted<::Kept<MARQUEE::ELLIPSE>>("tool.elliptical")) &&
  SESSION::VALUES::offer(parted<::Kept<MARQUEE::LASSO>>("tool.lasso")) &&
  SESSION::VALUES::offer(parted<::Joined>("selection"));

}  // namespace
