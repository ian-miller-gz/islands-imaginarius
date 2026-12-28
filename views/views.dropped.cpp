// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.dropped.hpp"

#include <string_view>

#include <island/graphics/text/text.hpp>
#include <island/input.drop.hpp>

#include "../cartridge.hpp"
#include "../session.hpp"
#include "raised/raised.hpp"
#include "split/split.hpp"
#include "views.frame.hpp"
#include "views.press.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

void (*taker)(const Vector<String> &, Whole, VIEWPORT::Point) = nullptr;

auto holds(const GFX::Viewport &view, Float x, Float y) -> Flag {
  return x >= view.x && x < view.x + view.w && y >= view.y &&
         y < view.y + view.h;
}

auto under() -> Whole {
  const INPUT::Pointer &pointer = INPUT::GET::pointer();
  if (*RAISED::GET::standing() != '\0') return NONE;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region)
    if (
      PRESS::GET::shown(region) &&
      ::holds(SPLIT::GET::body(region), pointer.x, pointer.y))
      return region;
  return NONE;
}

void turned() {
  const Vector<String> paths = INPUT::DROP::taken();
  if (paths.empty()) return;
  const Whole region = ::under();
  const Flag tabs = INPUT::DROP::GET::chord().control || region == NONE;
  if (tabs || ::taker == nullptr) {
    for (const String &path : paths) SESSION::FILING::open(path);
    return;
  }
  const INPUT::Pointer &pointer = INPUT::GET::pointer();
  const Float scale = GFX::TEXT::GET::scale();
  ::taker(
    paths, region,
    VIEWPORTS::GET::at(region, pointer.x / scale, pointer.y / scale));
}

const Flag filed =
  VIEWS::offer(Turn{.name = "dropped", .stage = TURN, .turn = ::turned});

}  // namespace

void PHOTO::VIEWS::DROPPED::place(
  void (*take)(const Vector<String> &paths, Whole region, VIEWPORT::Point at)) {
  ::taker = take;
}
