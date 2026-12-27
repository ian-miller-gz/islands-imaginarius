// SPDX-License-Identifier: AGPL-3.0-or-later
#include "layers.mask.hpp"

#include <memory>

#include "../../session.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Picture;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace STACK = PICTURE::STACK;

constexpr STRING::Hot MASKING = "note.masking", LOCKED = "note.locked";
constexpr Whole SHARE = 32;

void applied(Whole document, Whole layer) {
  const Picture &picture = DOCUMENTS::GET::picture(document);
  if (!STACK::applies(picture, layer)) return;
  const auto work =
    std::make_shared<STACK::Applied>(STACK::Applied{picture, layer});
  static_cast<void>(MAKING::begin(
    document, {.note = ::MASKING,
               .turn = [work] { return STACK::turn(*work, ::SHARE); },
               .land =
                 [work, document] {
                   static_cast<void>(
                     DOCUMENTS::apply(document, STACK::done(*work)));
                 }}));
}

auto locked(Whole document, Whole layer) -> Flag {
  const Picture &picture = DOCUMENTS::GET::picture(document);
  if (!PICTURE::layer(picture, layer).facts.locked) return false;
  FOOT::note(FOOT::TOLD, ::LOCKED);
  LAYERS::light(document, layer, true);
  return true;
}

}  // namespace

void PHOTO::VIEWS::LAYERS::MASK::add(Whole document, Whole layer, Veil veil) {
  if (::locked(document, layer)) return;
  static_cast<void>(edit(document, [layer, veil](const Picture &picture) {
    return STACK::veiled(picture, layer, veil);
  }));
}

void PHOTO::VIEWS::LAYERS::MASK::pressed(
  Whole document, Whole layer, Flag hides) {
  if (DOCUMENTS::GET::picture(document).selection)
    return add(document, layer, hides ? STACK::REST : STACK::CHOSEN);
  add(document, layer, hides ? STACK::HIDE : STACK::REVEAL);
}

void PHOTO::VIEWS::LAYERS::MASK::remove(Whole document, Whole layer) {
  if (::locked(document, layer)) return;
  static_cast<void>(edit(document, [layer](const Picture &picture) {
    return STACK::masked(picture, layer, nullptr);
  }));
}

void PHOTO::VIEWS::LAYERS::MASK::apply(Whole document, Whole layer) {
  static_cast<void>(
    act(document, [document, layer] { ::applied(document, layer); }));
}

void PHOTO::VIEWS::LAYERS::MASK::turn(Whole document, Whole layer) {
  static_cast<void>(change(document, layer, [](PICTURE::Facts &facts) {
    facts.masked = !facts.masked;
  }));
}

void PHOTO::VIEWS::LAYERS::MASK::link(Whole document, Whole layer) {
  static_cast<void>(change(document, layer, [](PICTURE::Facts &facts) {
    facts.linked = !facts.linked;
  }));
}
