// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.lines.hpp"
#include "layers.marks.hpp"
#include "layers.tree.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LAYERS::Press;
using PICTURE::Face;
using PICTURE::Picture;

auto faced(const Picture &picture, Whole number) -> Face {
  if (number == picture.aimed) return picture.face;
  const PICTURE::Layer &layer = PICTURE::layer(picture, number);
  return layer.mask && !LAYERS::pictured(layer) ? PICTURE::MASK : PICTURE::BODY;
}

void joined(const Press &press, const Picture &picture) {
  Vector<Whole> chosen = picture.chosen;
  const Whole layer = press.layer;
  if (std::erase(chosen, layer) > 0)
    return LAYERS::choose(press.document, picture.aimed, chosen, picture.face);
  if (layer == picture.aimed) {
    if (chosen.empty()) return;
    const Whole next = chosen.back();
    chosen.pop_back();
    return LAYERS::choose(press.document, next, chosen, PICTURE::BODY);
  }
  chosen.push_back(picture.aimed);
  LAYERS::choose(press.document, layer, chosen, ::faced(picture, layer));
}

void ran(const Press &press, const Picture &picture) {
  const Whole from = LAYERS::line(picture.aimed);
  if (from == NONE) return;
  const auto [first, last] = std::minmax({from, press.line});
  Vector<Whole> chosen;
  for (Whole line = first; line <= last; ++line)
    if (line != from) chosen.push_back(LAYERS::layer(line));
  LAYERS::choose(press.document, picture.aimed, chosen, picture.face);
}

void chose(const Press &press) {
  const Picture &picture = SESSION::DOCUMENTS::GET::picture(press.document);
  const Flag title = press.cell == LAYERS::TITLE;
  if (press.alt) return;
  if (press.control) return title ? ::joined(press, picture) : void();
  if (press.shift)
    return press.cell == LAYERS::VEIL ? void() : ::ran(press, picture);
  const Face face = press.cell == LAYERS::VEIL ? PICTURE::MASK
                    : title                    ? ::faced(picture, press.layer)
                                               : PICTURE::BODY;
  const Flag veil = press.cell == LAYERS::VEIL;
  PROPERTY::veil(press.document, veil ? press.layer : 0);
  LAYERS::choose(press.document, press.layer, {}, face);
}

}  // namespace

void PHOTO::VIEWS::LAYERS::clicked(const Press &press) {
  if (press.cell == FOLD) return fold(press.document, press.layer, press.alt);
  if (press.alt && press.seam != NONE)
    return clip(press.document, layer(press.seam));
  if (press.cell == TITLE || press.cell == THUMB || press.cell == VEIL)
    ::chose(press);
}

auto PHOTO::VIEWS::LAYERS::picked(const Picture &picture, Whole layer) -> Flag {
  return picture.aimed == layer || std::ranges::contains(picture.chosen, layer);
}
