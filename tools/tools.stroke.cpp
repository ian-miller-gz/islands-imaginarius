// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.stroke.hpp"

#include "tools.stroke.internal.hpp"

using namespace PHOTO::PICTURE;

auto PHOTO::TOOLS::STROKE::begin(
  const Picture &picture, const Tip &tip, const Paint &paint, Channel flow)
  -> std::shared_ptr<Stroke> {
  const Float part = Float(flow) * 100.0f / Float(PALETTE::WHOLE);
  return std::make_shared<Stroke>(Stroke{
    .before = picture,
    .drawn = picture,
    .paint = paint,
    .trail = begin(picture.size, tip, part)});
}

void PHOTO::TOOLS::STROKE::reach(Stroke &stroke, const Place &place) {
  reach(stroke.trail, place);
}

void PHOTO::TOOLS::STROKE::look(Stroke &stroke, const Window &seen) {
  stroke.seen = seen;
}

auto PHOTO::TOOLS::STROKE::owed(const Stroke &stroke) -> Whole {
  return stroke.trail.stale.size();
}

auto PHOTO::TOOLS::STROKE::covered(const Stroke &stroke) -> Cover {
  return covered(stroke.trail);
}
