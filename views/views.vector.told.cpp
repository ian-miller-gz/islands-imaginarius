// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "views.surface.hpp"
#include "views.vector.hpp"

using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

auto PHOTO::VIEWS::VECTOR::GET::rule() -> PICTURE::Rule {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return nullptr;
  const PICTURE::Picture &picture = SURFACE::GET::shown(front);
  const PICTURE::Layer &layer = PICTURE::layer(picture, picture.aimed);
  const Flag drawn =
    layer.form == PICTURE::TYPE || layer.form == PICTURE::SHAPE;
  return drawn ? layer.rule : nullptr;
}
