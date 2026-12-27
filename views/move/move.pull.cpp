// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <string_view>

#include "../../session.hpp"
#include "move.pull.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using MOVE::pull;
using PRESS::Pull;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr std::array<std::string_view, 2> VIEWERS = {"hand", "zoom"};

auto idle() -> Flag { return pull().press.document == 0; }

auto moves(const Pull &press) -> Flag {
  const std::string_view hand = ROSTER::GET::hand().name;
  if (!::idle()) return false;
  return MOVE::handed() ||
         (press.control && !std::ranges::contains(::VIEWERS, hand));
}

auto inside(const Pull &press) -> Flag {
  if (!::idle() || !SELECTION::GET::carries() || press.shift || press.alt)
    return false;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(press.document);
  const PICTURE::Cell at = VIEWPORT::cell(press.from);
  if (picture.piece) return PICTURE::PIECE::holds(*picture.piece, at);
  return picture.selection && SELECTION::join(press) == TOOLS::SELECT::NEW &&
         PICTURE::chosen(*picture.selection, at);
}

void begun(const Pull &press) {
  const auto piece = DOCUMENTS::GET::picture(press.document).piece;
  const Flag pixels = MOVE::handed() || press.control;
  const Flag automatic =
    MOVE::choice().automatic != (MOVE::handed() && press.control);
  pull() = {
    .from = VIEWPORT::cell(press.from),
    .wish = {
      .outline = !pixels && (!piece || piece->chosen),
      .copy = pixels && press.alt}};
  if (pixels && automatic) MOVE::pick(press.document, pull().from);
}

void turned(const Pull &press) {
  if (press.opened) ::begun(press);
  pull().press = press;
}

auto waits() -> Flag { return !::idle() && pull().press.closed; }

void dropped() { static_cast<void>(MOVE::drop()); }

auto taker(STRING::Hot name, auto (*wants)(const Pull &)->Flag)
  -> PRESS::Taker {
  return {
    .name = name,
    .rank = PRESS::PIECE,
    .wants = wants,
    .turn = ::turned,
    .drop = ::dropped};
}

const Flag filed = PRESS::offer(::taker(MOVE::NAME, ::moves)) &&
                   PRESS::offer(::taker("move.inside", ::inside)) &&
                   STEPS::offer(
                     STEPS::Step{
                       .name = MOVE::NAME,
                       .rank = STEPS::PULL,
                       .escape = [] { return ::waits() && MOVE::drop(); },
                       .stands = ::waits,
                       .ends = true});

}  // namespace
