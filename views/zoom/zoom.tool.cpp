// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <string_view>

#include "zoom.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PRESS::Pull;

constexpr STRING::Hot NAME = "zoom";
constexpr KEYS::Row KEY = {
  .area = "Tools", .act = "Zoom", .chord = {.code = Whole('Z')}};
constexpr Float SLACK = 4.0f;
constexpr Float DOUBLE = 100.0f;

struct Held {
  Whole region = 0, document = 0;
  VIEWPORT::Stand before;
  VIEWPORT::Stand stand;
  Float from = 0.0f;
  Flag pulled = false;
};
Held held;

auto spot(Whole region) -> Float {
  return GUI::GET::spot(SPLIT::GET::page(region)).x;
}

auto wants(const Pull &pull) -> Flag {
  const Flag ours = !ROSTER::GET::lent() &&
                    std::string_view(ROSTER::GET::hand().name) == ::NAME;
  if (!ours && !ZOOM::GET::spaced()) return false;
  const Whole region = pull.region;
  const VIEWPORT::Stand now = VIEWPORTS::GET::standing(region);
  const VIEWPORT::Point middle = VIEWPORT::middle(
    VIEWPORTS::GET::window(region).from, VIEWPORTS::GET::screen(region),
    now.scale);
  ::held = {
    region, pull.document, now, {now.scale, middle, false}, ::spot(region)};
  return true;
}

auto larger(Flag alt) -> Flag { return (ZOOM::got().front() > 0.0f) == alt; }

void turned(const Pull &pull) {
  const Float across = ::spot(pull.region) - ::held.from;
  ::held.pulled = ::held.pulled || std::abs(across) >= ::SLACK;
  const Float scale = ::held.stand.scale;
  if (::held.pulled)
    VIEWPORTS::stand(
      pull.region,
      VIEWPORT::about(
        ::held.stand, pull.from, scale * std::exp2(across / ::DOUBLE)));
  else if (pull.closed)
    VIEWPORTS::stand(
      pull.region,
      VIEWPORT::about(
        ::held.stand, pull.from, VIEWPORT::stepped(scale, ::larger(pull.alt) ? 1 : -1)));
}

void dropped() {
  if (REGIONS::GET::document(::held.region) == ::held.document)
    VIEWPORTS::stand(::held.region, ::held.before);
}

const Flag filed = ROSTER::offer(
                     ROSTER::Tool{
                       .name = ::NAME,
                       .key = ::KEY,
                       .slot = 17,
                       .twice = [] { static_cast<void>(ZOOM::to(1.0f)); },
                       .options = &ZOOM::sheet(),
                       .got = ZOOM::got,
                       .set = ZOOM::set,
                       .act = [](Whole field) { ZOOM::press(field - 1); }}) &&
                   PRESS::offer(
                     {.name = ::NAME,
                      .rank = PRESS::HAND,
                      .wants = ::wants,
                      .turn = ::turned,
                      .drop = ::dropped});

}  // namespace
