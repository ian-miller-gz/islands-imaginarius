// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "layers.fills.hpp"
#include "layers.mask.hpp"
#include "layers.order.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace STACK = PICTURE::STACK;

constexpr STRING::Hot LIMIT = "note.limit";

void erased(Whole document) {
  if (LAYERS::MASK::ask(document)) return;
  LAYERS::discard(document, {LAYERS::PAGE, LAYERS::DELETES});
}

void masked(Whole document) {
  LAYERS::MASK::pressed(
    document, DOCUMENTS::GET::picture(document).aimed,
    GUI::GET::chorded(LAYERS::GET::page()).alt);
}

struct Button {
  STRING::Hot id = "";
  void (*act)(Whole document) = nullptr;
  auto (*able)(const PICTURE::Picture &picture) -> Flag = nullptr;
};
constexpr auto ALWAYS = [](const PICTURE::Picture &) { return true; };
constexpr Button BUTTONS[] = {
  {LAYERS::STYLES,
   [](Whole) { MENU::raise(STYLE::MENU, {LAYERS::PAGE, LAYERS::STYLES}); },
   [](const PICTURE::Picture &picture) {
     return STYLE::GET::able(PICTURE::layer(picture, picture.aimed));
   }},
  {LAYERS::MASKS, ::masked,
   [](const PICTURE::Picture &picture) {
     return !PICTURE::layer(picture, picture.aimed).mask;
   }},
  {LAYERS::ADJUSTS,
   [](Whole) { MENU::raise(LAYERS::FILLS::BOTH, {LAYERS::PAGE, LAYERS::ADJUSTS}); },
   ::ALWAYS},
  {LAYERS::GROUPS, LAYERS::group, ::ALWAYS},
  {LAYERS::ADD, LAYERS::add, ::ALWAYS},
  {LAYERS::DELETES, ::erased, [](const PICTURE::Picture &picture) {
     return picture.layers.size() > 1 ||
            (picture.face == PICTURE::MASK &&
             PICTURE::STACK::applies(picture, picture.aimed));
   }}};

}  // namespace

void PHOTO::VIEWS::LAYERS::add(Whole document) {
  if (DOCUMENTS::GET::picture(document).layers.size() >= STACK::MOST)
    return FOOT::note(FOOT::TOLD, ::LIMIT);
  static_cast<void>(edit(document, [](const PICTURE::Picture &picture) {
    return STACK::added(picture, STACK::blank(picture));
  }));
}

void PHOTO::VIEWS::LAYERS::foot() {
  const GUI::Handle page = GET::page();
  const Whole front = DOCUMENTS::GET::front();
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(front);
  for (const auto &[id, act, able] : ::BUTTONS) {
    const Flag ready = front != 0 && able(picture);
    const STRING::Hot rest = ready ? "entry" : "idle";
    const String mark = String(id) + ".mark";
    GUI::set(page, id, GUI::Style{door() == id ? "selected" : rest});
    GUI::set(page, mark.c_str(), GUI::Style{ready ? "layer.on" : "layer.off"});
    if (ready && GUI::GET::clicked(page, id)) act(front);
  }
}
