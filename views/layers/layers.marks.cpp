// SPDX-License-Identifier: AGPL-3.0-or-later
#include "layers.marks.hpp"

#include <algorithm>

#include <island/graphics/text/text.hpp>

#include "../../composite.hpp"
#include "layers.thumbs.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LAYERS::THUMBS::SIDE;
using PICTURE::Layer;

constexpr Float ROW = 44.0f, MARK = 16.0f, NORTH = 2.0f, HALF = 2.0f;
constexpr STRING::Hot FRAME = "thumb.frame", RIM = "outline";

void framed(
  GUI::Handle page, const String &id, PICTURE::Size size, Float x,
  Flag taking) {
  const Float scale = GFX::TEXT::GET::scale();
  const Whole side = LAYERS::THUMBS::store().side;
  const auto [w, h] = COMPOSITE::THUMB::fit(size, std::max<Whole>(side, 1));
  const Float wide = Float(w) / scale + ::HALF,
              deep = Float(h) / scale + ::HALF;
  const auto before = [&](Whole length) {
    return Float((std::max(side, length) - length) / 2) / scale - 1.0f;
  };
  GUI::set(page, id.c_str(), GUI::Position{x + before(w), ::NORTH + before(h)});
  GUI::set(page, id.c_str(), GUI::Extent{wide, deep});
  GUI::set(page, id.c_str(), GUI::Style{taking ? ::RIM : ::FRAME});
}

void forked(
  GUI::Handle page, const String &row, const Layer &layer, Float x,
  Flag folded) {
  const Flag group = layer.form == PICTURE::GROUP;
  const String fold = row + ".fold", mark = fold + ".mark",
               clip = row + ".bent";
  GUI::set(page, fold.c_str(), GUI::Visibility{group});
  GUI::set(page, fold.c_str(), GUI::Position{x, 0.0f});
  GUI::set(
    page, mark.c_str(), GUI::Image{folded ? "mark.fold" : "mark.unfold"});
  GUI::set(page, clip.c_str(), GUI::Visibility{!group && layer.facts.clipped});
  GUI::set(page, clip.c_str(), GUI::Position{x, (::ROW - ::MARK) / ::HALF});
}

void masked(
  GUI::Handle page, const String &row, const Layer &layer, Float x,
  Flag taking) {
  const String veil = row + ".veil", off = row + ".off";
  const Float in = (SIDE - ::MARK) / ::HALF;
  GUI::set(page, veil.c_str(), GUI::Visibility{layer.mask != nullptr});
  GUI::set(
    page, off.c_str(), GUI::Visibility{layer.mask && !layer.facts.masked});
  if (!layer.mask) return;
  ::framed(page, veil, layer.mask->size, x, taking);
  GUI::set(page, off.c_str(), GUI::Position{x + in, ::NORTH + in});
}

}  // namespace

void PHOTO::VIEWS::LAYERS::marked(
  GUI::Handle page, const String &row, const PICTURE::Picture &picture,
  const PICTURE::TREE::Line &line) {
  const Layer &layer = PICTURE::layer(picture, line.layer);
  const Seats at = seats(layer, line.depth);
  const Flag aimed = layer.number == LAYERS::aimed(picture);
  const Flag veiled = picture.face == PICTURE::MASK;
  const Flag bodied = picture.face == PICTURE::BODY;
  const String mark = row + ".mark", rim = row + ".rim";
  const Float in = (SIDE - ::MARK) / ::HALF;
  ::forked(page, row, layer, at.fold, line.folded);
  GUI::set(page, mark.c_str(), GUI::Visibility{!pictured(layer)});
  GUI::set(page, mark.c_str(), GUI::Position{at.thumb + in, ::NORTH + in});
  GUI::set(page, mark.c_str(), GUI::Image{marking(layer).c_str()});
  GUI::set(page, rim.c_str(), GUI::Visibility{pictured(layer)});
  ::framed(page, rim, picture.size, at.thumb, aimed && bodied);
  ::masked(page, row, layer, at.mask, aimed && veiled);
}
