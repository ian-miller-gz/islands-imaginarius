// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "property.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::PICTURE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot ON = "layer.on", OFF = "layer.off";

auto aimed(const Picture &picture) -> const Layer & {
  return PICTURE::layer(picture, picture.aimed);
}

void laid(const std::function<Edit(const Picture &picture)> &maker) {
  const Whole front = DOCUMENTS::GET::front();
  if (!VIEWS::PIECE::GET::idle(front) || !DOCUMENTS::ready(front)) return;
  static_cast<void>(
    DOCUMENTS::apply(front, maker(DOCUMENTS::GET::picture(front))));
}

void clipped() {
  ::laid([](const Picture &picture) {
    return STACK::clipped(
      picture, picture.aimed, !::aimed(picture).facts.clipped);
  });
}

void shown() {
  ::laid([](const Picture &picture) {
    Facts facts = ::aimed(picture).facts;
    facts.shown = !facts.shown;
    return STACK::changed(picture, {{picture.aimed, std::move(facts)}});
  });
}

void reset() {
  const SHEET::Sheet *sheet = PROPERTY::stands().sheet;
  if (sheet != nullptr) PROPERTY::land(SHEET::rest(*sheet));
}

void removed() {
  ::laid([](const Picture &picture) {
    return PROPERTY::locked(picture) ? PICTURE::edit(STACKED, picture, picture)
                                     : STACK::removed(picture, picture.aimed);
  });
}

auto turnable(const Picture &picture) -> Flag {
  return ::aimed(picture).facts.clipped ||
         STACK::clippable(picture, picture.aimed);
}

auto moved(const Picture &) -> Flag {
  const SHEET::Sheet *sheet = PROPERTY::stands().sheet;
  return sheet != nullptr && PROPERTY::values() != SHEET::rest(*sheet);
}

struct Button {
  STRING::Hot id = "";
  void (*act)() = nullptr;
  auto (*able)(const Picture &picture) -> Flag = nullptr;
};
constexpr auto ALWAYS = [](const Picture &) { return true; };
constexpr Button BUTTONS[] = {
  {"property.clip", ::clipped, ::turnable},
  {"property.eye", ::shown, ::ALWAYS},
  {"property.reset", ::reset, ::moved},
  {"property.delete", ::removed,
   [](const Picture &picture) { return picture.layers.size() > 1; }}};

}  // namespace

void PHOTO::VIEWS::PROPERTY::foot(GUI::Handle page) {
  if (stands().held == nullptr || !stands().held->footed) return;
  const Picture &picture = DOCUMENTS::GET::picture(DOCUMENTS::GET::front());
  for (const auto &[id, act, able] : ::BUTTONS) {
    const Flag ready = able(picture);
    const Flag down =
      id == ::BUTTONS[0].id && ::aimed(picture).facts.clipped;
    const String mark = String(id) + ".mark";
    GUI::set(
      page, id, GUI::Style{down ? "selected" : ready ? "entry" : "idle"});
    GUI::set(page, mark.c_str(), GUI::Style{ready ? ::ON : ::OFF});
    if (ready && GUI::GET::clicked(page, id)) return act();
  }
  GUI::set(
    page, "property.eye.mark",
    GUI::Image{::aimed(picture).facts.shown ? "mark.eye" : "mark.hidden"});
}
