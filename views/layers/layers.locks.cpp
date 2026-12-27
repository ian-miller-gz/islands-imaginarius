// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "layers.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::PICTURE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

struct Lock {
  STRING::Hot id = "";
  Flag Facts::*fact = nullptr;
};
constexpr Lock LOCKS[] = {
  {"layers.clear", &Facts::clear},
  {"layers.paint", &Facts::paint},
  {"layers.place", &Facts::place},
  {"layers.locked", &Facts::locked}};

void turned(Whole document, Flag Facts::*fact) {
  static_cast<void>(LAYERS::edit(document, [fact](const Picture &picture) {
    const Flag on = !(layer(picture, picture.aimed).facts.*fact);
    return STACK::changed(
      picture,
      LAYERS::altered(picture, [fact, on](Facts &facts) { facts.*fact = on; }));
  }));
}

}  // namespace

void PHOTO::VIEWS::LAYERS::clear(Whole document) {
  ::turned(document, &Facts::clear);
}

void PHOTO::VIEWS::LAYERS::locks() {
  const GUI::Handle page = GET::page();
  const Whole front = DOCUMENTS::GET::front();
  const Picture &picture = LAYERS::shown();
  for (const auto &[id, fact] : ::LOCKS) {
    const String mark = String(id) + ".mark";
    const Flag on =
      front != 0 && PICTURE::layer(picture, aimed(picture)).facts.*fact;
    const STRING::Hot rest = front == 0 ? "idle" : "entry";
    GUI::set(page, id, GUI::Style{on ? "selected" : rest});
    GUI::set(
      page, mark.c_str(), GUI::Style{front == 0 ? "layer.off" : "layer.on"});
    if (front != 0 && GUI::GET::clicked(page, id)) ::turned(front, fact);
  }
}
