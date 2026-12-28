// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <cmath>
#include <string_view>

#include "crop.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VIEWS::CROP::act;
using VIEWS::CROP::Crop;

constexpr STRING::Hot CUT = "act.crop", TURNED = "act.crop.turned";
constexpr std::array<std::string_view, 2> BOXED = {SIZED::NAME, "rotate"};

auto framed(const Crop &crop) -> PICTURE::FRAME::Frame {
  return {
    std::llround(crop.middle.x - crop.w / 2),
    std::llround(crop.middle.y - crop.h / 2), Whole(std::llround(crop.w)),
    Whole(std::llround(crop.h))};
}

}  // namespace

auto PHOTO::VIEWS::CROP::free() -> Flag {
  if (act().document == 0 || *FORM::GET::standing() != '\0') return false;
  if (TRANSFORM::GET::standing(act().document) || ROSTER::GET::lent())
    return false;
  return !std::ranges::contains(
    ::BOXED, std::string_view(RAISED::GET::standing()));
}

auto PHOTO::VIEWS::CROP::apply() -> Flag {
  if (!free() || !GET::cuts() || act().pulled) return false;
  if (FRAMING::GET::working()) return false;
  const Crop &crop = act().now.crop;
  if (crop.angle == 0)
    FRAMING::ask(act().document, ::framed(crop), ::CUT);
  else
    FRAMING::ask(act().document, TOOLS::CROP::want(crop), ::TURNED);
  return true;
}

auto PHOTO::VIEWS::CROP::cancel() -> Flag {
  if (FRAMING::GET::working() || !GET::cuts()) return false;
  choice().shape = {};
  Act &now = act();
  const Crop whole = TOOLS::CROP::whole(now.size);
  now.start = now.now = {whole, {}, whole.middle};
  now.past.clear();
  now.future.clear();
  return true;
}
