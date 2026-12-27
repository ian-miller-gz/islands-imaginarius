// SPDX-License-Identifier: AGPL-3.0-or-later
#include "property.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::PICTURE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot OWN = "property.own", VEIL = "property.veil";
constexpr STRING::Hot MARK = "property.own.mark";

struct Asked {
  Whole document = 0, layer = 0;
};
Asked asked;

auto sided(const Picture &picture) -> Flag {
  const Layer &layer = PICTURE::layer(picture, picture.aimed);
  return layer.mask != nullptr && layer.rule != nullptr;
}

void put(GUI::Handle page, STRING::Hot id, Flag stands, Flag front) {
  GUI::set(page, id, GUI::Visibility{stands});
  GUI::set(page, id, GUI::Style{front ? "selected" : "entry"});
}

}  // namespace

void PHOTO::VIEWS::PROPERTY::veil(Whole document, Whole layer) {
  ::asked = {document, layer};
}

auto PHOTO::VIEWS::PROPERTY::veiled(const Picture &picture) -> Flag {
  const Layer &layer = PICTURE::layer(picture, picture.aimed);
  if (picture.face != MASK || layer.mask == nullptr) return false;
  return !::sided(picture) || (::asked.document == DOCUMENTS::GET::front() &&
                               ::asked.layer == picture.aimed);
}

void PHOTO::VIEWS::PROPERTY::sides(GUI::Handle page) {
  const Whole front = DOCUMENTS::GET::front();
  const Picture &picture = DOCUMENTS::GET::picture(front);
  const Flag stands = front != 0 && ::sided(picture);
  if (stands && GUI::GET::clicked(page, ::OWN)) veil(front, 0);
  if (stands && GUI::GET::clicked(page, ::VEIL)) {
    veil(front, picture.aimed);
    DOCUMENTS::choose(front, picture.aimed, picture.chosen, MASK);
  }
  const Flag veiled = stands && PROPERTY::veiled(picture);
  ::put(page, ::OWN, stands, !veiled);
  ::put(page, ::VEIL, stands, veiled);
  if (stands)
    GUI::set(
      page, ::MARK,
      GUI::Image{
        LAYERS::mark(PICTURE::layer(picture, picture.aimed).rule->name)});
}
