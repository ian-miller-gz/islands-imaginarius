// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "../views.picked.hpp"
#include "values.curves.hpp"
#include "values.pick.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VALUES::CURVES::Stroke;

constexpr STRING::Hot LINE = "curves.line";
constexpr Float REACH = 4.0f, MOST = 255.0f;
constexpr Float FAR = 1e6f;

}  // namespace

auto PHOTO::VIEWS::VALUES::CURVES::picked(
  STRING::Hot page, Shown &shown, const Knots &now) -> std::optional<Stroke> {
  if (std::string_view(page) != FORM::NAME) return std::nullopt;
  PICKED::ask(page, ::LINE);
  const auto pick = PICKED::take(page);
  if (!pick) return std::nullopt;
  if (pick->began) {
    const Float in = SAMPLE::tone(pick->colour, shown.channel);
    shown.first = now;
    shown.tone = {in, RECIPE::CURVE::at(RECIPE::CURVE::spline(now), in)};
  }
  shown.back = pick->dropped;
  return Stroke{
    .at = {shown.tone.in, std::clamp(shown.tone.out + pick->up, 0.0f, ::MOST)},
    .reach = ::REACH,
    .room = ::FAR,
    .pressed = pick->began,
    .held = !pick->ended,
    .lifted = pick->ended};
}
