// SPDX-License-Identifier: AGPL-3.0-or-later
#include "fill.stroke.hpp"

#include <algorithm>
#include <array>

#include "../../session.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace EDGE = FILL::EDGE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole RANK = 220;

constexpr Whole COLOUR = 1, PARTS = 4;

auto sheet() -> const SHEET::Sheet & {
  static const SHEET::Sheet own{
    .name = "stroke",
    .title = "edit.stroke",
    .fields = {
      {.id = "width",
       .least = 1,
       .most = TOOLS::EDGING::WIDEST,
       .resting = 3,
       .bend = 3},
      {.id = "colour", .kind = SHEET::COLOUR},
      {.id = "side",
       .kind = SHEET::CHOICE,
       .resting = TOOLS::EDGING::CENTRE,
       .words = {"inside", "middle", "outside"}},
      {.id = "mode", .kind = SHEET::CHOICE, .words = ROWS::modes()},
      {.id = "opacity", .least = 1, .resting = 100}}};
  return own;
}

SHEET::Values last;

auto begun(const SHEET::Sheet &sheet, Flag fresh) -> SHEET::Values {
  SHEET::Values values =
    fresh || ::last.empty() ? SHEET::rest(sheet) : ::last;
  const auto [red, green, blue, alpha] = SESSION::COLOURS::GET::first();
  std::ranges::copy(
    std::array{Float(red), Float(green), Float(blue), Float(alpha)},
    values.begin() + ::COLOUR);
  return values;
}

auto able() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  return front != 0 &&
         DOCUMENTS::GET::picture(front).face != PICTURE::QUICK;
}

const Flag filed = VIEWS::offer(
  Turn{.name = "fill.stroke.row", .stage = HEAD, .turn = [] {
         static Flag done = false;
         if (done) return;
         done = FORM::offer(
           FORM::Form{
             .sheet = ::sheet(),
             .use = FORM::EDIT,
             .menu = "edit",
             .rank = ::RANK,
             .able = ::able,
             .open = EDGE::open,
             .begins = ::begun,
             .tried = EDGE::show,
             .rest = EDGE::rest,
             .land =
               [](const SHEET::Values &values) {
                 ::last = values;
                 EDGE::land(values);
               },
             .drop = [] { static_cast<void>(EDGE::drop()); }});
       }});

}  // namespace
