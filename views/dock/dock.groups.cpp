// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "dock.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCK = PHOTO::VIEWS::DOCK;
using PHOTO::DOCK::Want;

constexpr Float LEASTS[] = {120.0f, 96.0f, 196.0f};

constexpr Float HAIR = 1e-3f;

Float deepest = 0.0f;
std::array<ROOM::Box, DOCK::GROUPS> boxes;

auto wished(const DOCK::Panel &panel) -> Float {
  if (panel.wanted == nullptr) return 0.0f;
  return std::ceil(panel.wanted()) + PHOTO::DOCK::HEAD;
}

auto moved() -> Flag {
  return !std::ranges::equal(
    DOCK::stands(), DOCK::first(),
    [](const DOCK::Stand &now, const DOCK::Stand &first) {
      return std::abs(now.share - first.share) < ::HAIR;
    });
}

}  // namespace

auto PHOTO::VIEWS::DOCK::wants() -> Vector<Want> {
  Vector<Want> wants;
  for (Whole group = 0; group < GROUPS; ++group) {
    const Panel *one = front(group);
    const auto &[share, folded, name] = stands()[group];
    Want want = {
      .share = one == nullptr ? 0.0f : share,
      .least = ::LEASTS[group],
      .folded = folded};
    if (one != nullptr && group == PROPERTIES) want.wanted = ::wished(*one);
    wants.push_back(want);
  }
  Float &wanted = wants[PROPERTIES].wanted;
  wanted = ::deepest = std::max(::deepest, wanted);
  if (::moved()) wanted = 0.0f;
  return wants;
}

void PHOTO::VIEWS::DOCK::forget() { ::deepest = 0.0f; }

void PHOTO::VIEWS::DOCK::reckon() {
  const auto [x, top, w, h] = ROOM::GET::plan().column;
  const Vector<Want> wants = DOCK::wants();
  const Vector<Float> depths = PHOTO::DOCK::share(wants, h);
  Float y = top;
  for (Whole group = 0; group < GROUPS; ++group) {
    ::boxes[group] = {};
    if (w <= 0.0f || wants[group].share <= 0.0f) continue;
    ::boxes[group] = {x, y, w, depths[group]};
    y += depths[group] + PHOTO::DOCK::BAR;
  }
}

auto PHOTO::VIEWS::DOCK::box(Whole group) -> const ROOM::Box & {
  return ::boxes[group];
}
