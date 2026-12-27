// SPDX-License-Identifier: AGPL-3.0-or-later
#include "marquee.hpp"

#include <algorithm>
#include <string_view>
#include <utility>

#include "../../work.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using ROSTER::Tool;

struct Kept {
  STRING::Hot tool = "";
  Flag boxed = true;
  MARQUEE::Choice choice;
};
constinit Kept kept[] = {
  {MARQUEE::BOX}, {MARQUEE::ELLIPSE}, {MARQUEE::LASSO, false}};

auto found(std::string_view tool) -> Kept * {
  Kept *at = std::ranges::find(
    ::kept, tool, [](const Kept &one) { return std::string_view(one.tool); });
  return at == std::end(::kept) ? nullptr : at;
}

template <const STRING::Hot &NAME>
auto tool(const KEYS::Row &key, Whole slot, Whole rank = 0) -> Flag {
  return ROSTER::offer(
           Tool{
             .name = NAME,
             .key = key,
             .tip = [] { return ROSTER::Tip{.size = 1}; },
             .slot = slot,
             .rank = rank,
             .options = &MARQUEE::sheet(NAME),
             .got = [] { return MARQUEE::got(NAME); },
             .set = [](const SHEET::Values &to) { MARQUEE::set(NAME, to); }}) &&
         SELECTION::offer({.tool = NAME, .still = MARQUEE::still});
}

auto letter(STRING::Hot act, Char sign, Flag shared) -> KEYS::Row {
  return {
    .area = "Tools",
    .act = act,
    .chord = {.code = Whole(sign)},
    .shared = shared};
}

const Flag filed =
  ::tool<MARQUEE::BOX>(::letter("Rectangular marquee", 'M', true), 1) &&
  ::tool<MARQUEE::ELLIPSE>(::letter("Elliptical marquee", 'M', true), 1, 1) &&
  ::tool<MARQUEE::LASSO>(::letter("Lasso", 'L', true), 2);

}  // namespace

auto PHOTO::VIEWS::MARQUEE::act() -> Act & {
  static Act one;
  return one;
}

auto PHOTO::VIEWS::MARQUEE::drop() -> Flag {
  const Act last = std::exchange(act(), {});
  if (last.document == 0) return false;
  ANTS::hide(last.document, ANTS::HAND);
  SELECTION::cover(0);
  if (last.work) static_cast<void>(WORK::ACTS::halt(last.document));
  return true;
}

auto PHOTO::VIEWS::MARQUEE::hand() -> STRING::Hot {
  const Kept *kept = ::found(ROSTER::GET::hand().name);
  return kept == nullptr ? "" : kept->tool;
}

auto PHOTO::VIEWS::MARQUEE::choice(STRING::Hot tool) -> Choice & {
  Kept *kept = ::found(tool);
  return kept == nullptr ? ::kept->choice : kept->choice;
}

auto PHOTO::VIEWS::MARQUEE::boxed(STRING::Hot tool) -> Flag {
  const Kept *kept = ::found(tool);
  return kept != nullptr && kept->boxed;
}
