// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../views.rulers.hpp"
#include "shape.grip.hpp"

using namespace PHOTO;
using namespace PHOTO::VIEWS;

auto PHOTO::VIEWS::SHAPE::gripped(Whole document) -> PICTURE::Rule {
  if (document == 0 || document != SESSION::DOCUMENTS::GET::front()) return nullptr;
  if (*hand() == '\0' || ROSTER::GET::lent() || act().document != 0)
    return nullptr;
  if (!RULERS::GET::extras()) return nullptr;
  const PICTURE::Picture &picture = SESSION::DOCUMENTS::GET::picture(document);
  const PICTURE::Layer &layer = PICTURE::layer(picture, picture.aimed);
  const Flag free = !layer.facts.locked && !layer.facts.paint;
  if (layer.form != PICTURE::SHAPE || !free || !layer.rule) return nullptr;
  if (!PICTURE::TREE::shown(picture, layer.number)) return nullptr;
  const PICTURE::Rule rule = VECTOR::GET::rule();
  return rule && RESHAPE::held(*rule) ? rule : nullptr;
}
