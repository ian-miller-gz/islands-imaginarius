// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "pen.hpp"

using namespace PHOTO;
using namespace PHOTO::VIEWS;

auto PHOTO::VIEWS::PEN::named(Whole document) -> String {
  Vector<String> names;
  for (const PICTURE::Layer &layer :
       SESSION::DOCUMENTS::GET::picture(document).layers)
    names.push_back(layer.facts.name);
  return PHOTO::PALETTE::NAMES::next(
    names,
    PHOTO::TEXT::get(PEN::shapes() ? "field.mode.shape" : "path.title"));
}
