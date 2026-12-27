// SPDX-License-Identifier: AGPL-3.0-or-later
#include "layers.order.hand.hpp"

#include "../../session.hpp"
#include "layers.lines.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Picture;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Float WEST = 38.0f;

auto over(GUI::Handle page) -> TOOLS::CARRY::Point {
  const GUI::Position at = GUI::GET::spot(page);
  const GUI::Position from = GUI::GET::origin(page, LAYERS::LIST);
  const Float step =
    GUI::GET::pitch(page, LAYERS::LIST) + GUI::GET::pad(page, LAYERS::LIST);
  const Float first = Float(GUI::GET::first(page, LAYERS::LIST));
  return {at.x - from.x - ::WEST, (at.y - from.y) / step + first};
}

}  // namespace

auto PHOTO::VIEWS::LAYERS::pulled(const Press &press) -> Pull {
  const Picture &picture = DOCUMENTS::GET::picture(press.document);
  Pull pull{
    .document = press.document,
    .layer = press.layer,
    .copy = press.control,
    .free = PIECE::GET::idle(press.document),
    .layers = picked(picture, press.layer) ? PICTURE::TREE::chosen(picture)
                                           : Vector<Whole>{press.layer}};
  for (const Whole root : pull.layers) {
    const auto [from, count] = PICTURE::TREE::span(picture, root);
    for (Whole at = from; at < from + count; ++at)
      pull.held.insert(picture.layers[at].number);
  }
  return pull;
}

void PHOTO::VIEWS::LAYERS::follow(GUI::Handle page, Pull &pull) {
  const Picture &picture = DOCUMENTS::GET::picture(pull.document);
  const auto landing = TOOLS::CARRY::landed(picture, lines(), ::over(page));
  if (pull.edit.act.empty() || landing != pull.aim.landing)
    pull.edit = TOOLS::CARRY::dropped(picture, pull.layers, landing, pull.copy);
  const STRING::Hot door = doored(page);
  pull.aim = {door, landing, *door == '\0' && !PICTURE::none(pull.edit)};
}

void PHOTO::VIEWS::LAYERS::land(const Pull &pull) {
  const auto &[door, landing, lands] = pull.aim;
  if (*door != '\0') return given(door, pull.document, pull.layers);
  if (!lands) return;
  static_cast<void>(edit(
    pull.document,
    [layers = pull.layers, landing, copy = pull.copy](const Picture &picture) {
      return TOOLS::CARRY::dropped(picture, layers, landing, copy);
    }));
}
