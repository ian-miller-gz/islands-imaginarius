// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.lines.hpp"
#include "layers.mask.hpp"
#include "layers.order.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot LINE = "layers.drop", FRAME = "layers.into";
constexpr Float WEST = 38.0f, THICK = 2.0f, FOLD = 24.0f, DEEPEST = 48.0f;

auto inside(GUI::Handle page, STRING::Hot id) -> Flag {
  const auto [x, y] = GUI::GET::spot(page);
  const auto [west, north] = GUI::GET::origin(page, id);
  const auto [w, h] = GUI::GET::measured(page, id);
  return x >= west && x < west + w && y >= north && y < north + h;
}

struct Bar {
  Float line = 0.0f, up = 0.0f, west = 0.0f, deep = 0.0f;
};
void laid(GUI::Handle page, STRING::Hot id, const Bar &bar) {
  const GUI::Position list = GUI::GET::position(page, LAYERS::LIST);
  const GUI::Extent size = GUI::GET::measured(page, LAYERS::LIST);
  const Float step =
    GUI::GET::pitch(page, LAYERS::LIST) + GUI::GET::pad(page, LAYERS::LIST);
  const Float first = Float(GUI::GET::first(page, LAYERS::LIST));
  const Float y = (bar.line - first) * step - bar.up;
  GUI::set(page, id, GUI::Visibility{true});
  GUI::set(
    page, id,
    GUI::Position{
      list.x + bar.west, list.y + std::clamp(y, 0.0f, size.h - bar.deep)});
  GUI::set(page, id, GUI::Extent{size.w - bar.west, bar.deep});
}

}  // namespace

void PHOTO::VIEWS::LAYERS::pointed(GUI::Handle page, const Aim &aim) {
  cleared(page);
  if (!aim.lands) return;
  const auto &[gap, group, line, depth] = aim.landing;
  const Float in = std::min(Float(depth) * TOOLS::CARRY::INDENT, ::DEEPEST);
  if (line != NONE)
    return ::laid(
      page, ::FRAME, {Float(line), 0.0f, ::FOLD, GUI::GET::pitch(page, LIST)});
  const Whole below = LAYERS::line(PICTURE::STACK::layer(shown(), gap));
  const Whole last = lines().size();
  ::laid(
    page, ::LINE,
    {Float(below == NONE ? last : below), ::THICK, ::WEST + in, ::THICK});
}

void PHOTO::VIEWS::LAYERS::cleared(GUI::Handle page) {
  GUI::set(page, ::LINE, GUI::Visibility{false});
  GUI::set(page, ::FRAME, GUI::Visibility{false});
}

auto PHOTO::VIEWS::LAYERS::doored(GUI::Handle page) -> STRING::Hot {
  for (const STRING::Hot id : {MASKS, GROUPS, ADD, DELETES})
    if (::inside(page, id)) return id;
  return "";
}

void PHOTO::VIEWS::LAYERS::given(
  STRING::Hot door, Whole document, const Vector<Whole> &layers) {
  if (layers.empty()) return;
  if (door == String(MASKS))
    return MASK::pressed(document, layers.back(), false);
  if (door == String(DELETES)) return remove(document, layers);
  const Flag twins = door == String(ADD);
  static_cast<void>(
    edit(document, [layers, twins](const PICTURE::Picture &picture) {
      return twins ? PICTURE::STACK::twins(picture, layers)
                   : PICTURE::STACK::grouped(picture, layers);
    }));
}
