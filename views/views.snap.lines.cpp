// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.snap.lines.hpp"

#include <algorithm>

#include "../session.hpp"
#include "views.bounds.hpp"
#include "views.regions.hpp"
#include "views.rulers.hpp"
#include "views.surface.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PHOTO::RULER::SNAP::Lines;

constexpr Float HALF = 0.5f;

void edged(Lines &lines, const PICTURE::Window &box) {
  const auto add = [](Vector<Float> &places, Integer from, Integer to) {
    places.insert(
      places.end(), {Float(from), Float(from + to) * ::HALF, Float(to)});
  };
  add(lines.across, box.from.x, box.to.x);
  add(lines.down, box.from.y, box.to.y);
}

auto seen(const PICTURE::Window &box, const VIEWPORT::Window &view) -> Flag {
  return !PHOTO::ALIGN::empty(box) && Float(box.from.x) < view.to.x &&
         Float(box.to.x) > view.from.x && Float(box.from.y) < view.to.y &&
         Float(box.to.y) > view.from.y;
}

}  // namespace

auto PHOTO::VIEWS::SNAP::lines(const Asked &asked) -> Lines {
  const Whole document = REGIONS::GET::document(asked.region);
  const PICTURE::Picture &picture =
    SESSION::DOCUMENTS::GET::picture(document);
  const VIEWPORT::Window view = VIEWPORTS::GET::window(asked.region);
  Lines made;
  ::edged(made, PICTURE::window(picture.size));
  if (asked.guides && RULERS::GET::guides())
    for (const auto &[upright, at] : picture.guides)
      (upright ? made.across : made.down).push_back(at);
  for (const PICTURE::Layer &layer : picture.layers) {
    if (
      std::ranges::contains(asked.besides, layer.number) ||
      !PICTURE::TREE::shown(picture, layer))
      continue;
    const PICTURE::Window box = BOUNDS::box(layer);
    if (::seen(box, view)) ::edged(made, box);
  }
  return made;
}
